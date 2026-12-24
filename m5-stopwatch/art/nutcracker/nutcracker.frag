#version 300 es
// The Nutcracker Badge (Party Puck update 66): a wooden nutcracker soldier
// in a gold badge, modelled as distance fields and lit like a studio photo
// (key, fill and rim lights, soft shadows, ambient occlusion, reflections of
// two soft boxes in the lacquer and the gold, fur strands in the beard).
// render.js draws it in headless Chromium; the watch shows the pictures.
precision highp float;
uniform vec2 uRes;      // canvas size in pixels
uniform float uJaw;     // 0 shut, 1 wide open
uniform float uEye;     // gaze, -1 left .. 1 right (his left and right as we see them)
out vec4 outColor;

#define M_GOLD 1.0
#define M_BLACK 2.0
#define M_RED 3.0
#define M_SKIN 4.0
#define M_FUR 5.0
#define M_TEETH 6.0
#define M_MOUTH 7.0
#define M_EYE 8.0
#define M_PLUME 9.0
#define M_COAT 10.0

// ---- noise ----
float hash(vec3 p) {
  p = fract(p * 0.3183099 + 0.1);
  p *= 17.0;
  return fract(p.x * p.y * p.z * (p.x + p.y + p.z));
}
float noise(vec3 x) {
  vec3 i = floor(x), f = fract(x);
  f = f * f * (3.0 - 2.0 * f);
  return mix(mix(mix(hash(i), hash(i + vec3(1, 0, 0)), f.x),
                 mix(hash(i + vec3(0, 1, 0)), hash(i + vec3(1, 1, 0)), f.x), f.y),
             mix(mix(hash(i + vec3(0, 0, 1)), hash(i + vec3(1, 0, 1)), f.x),
                 mix(hash(i + vec3(0, 1, 1)), hash(i + vec3(1, 1, 1)), f.x), f.y), f.z);
}
// Fur: clumps plus fine strands, stretched along the way the hair lies.
float fur(vec3 p, vec3 stretch) {
  return 0.55 * noise(p * stretch * 0.16) + 0.30 * noise(p * stretch) + 0.15 * noise(p * stretch * 2.3);
}

// ---- shapes ----
float sdSphere(vec3 p, float r) { return length(p) - r; }
float sdEllipsoid(vec3 p, vec3 r) {
  float k0 = length(p / r), k1 = length(p / (r * r));
  return k0 * (k0 - 1.0) / k1;
}
float sdCapsule(vec3 p, vec3 a, vec3 b, float r) {
  vec3 pa = p - a, ba = b - a;
  float h = clamp(dot(pa, ba) / dot(ba, ba), 0.0, 1.0);
  return length(pa - ba * h) - r;
}
float sdCapsule2(vec3 p, vec3 a, vec3 b, float ra, float rb) {
  vec3 pa = p - a, ba = b - a;
  float h = clamp(dot(pa, ba) / dot(ba, ba), 0.0, 1.0);
  return length(pa - ba * h) - mix(ra, rb, h);
}
float sdRoundBox(vec3 p, vec3 b, float r) {
  vec3 q = abs(p) - b;
  return length(max(q, 0.0)) + min(max(q.x, max(q.y, q.z)), 0.0) - r;
}
float sdTorusZ(vec3 p, float R, float r) {  // lies in the xy plane
  vec2 q = vec2(length(p.xy) - R, p.z);
  return length(q) - r;
}
float sdTorusY(vec3 p, float R, float r) {
  vec2 q = vec2(length(p.xz) - R, p.y);
  return length(q) - r;
}
float sdRoundCyl(vec3 p, float R, float H, float rb) {
  vec2 d = vec2(length(p.xz) - (R - rb), abs(p.y) - (H - rb));
  return min(max(d.x, d.y), 0.0) + length(max(d, 0.0)) - rb;
}
float sdCappedCone(vec3 p, float h, float r1, float r2) {
  vec2 q = vec2(length(p.xz), p.y);
  vec2 k1 = vec2(r2, h);
  vec2 k2 = vec2(r2 - r1, 2.0 * h);
  vec2 ca = vec2(q.x - min(q.x, (q.y < 0.0) ? r1 : r2), abs(q.y) - h);
  vec2 cb = q - k1 + k2 * clamp(dot(k1 - q, k2) / dot(k2, k2), 0.0, 1.0);
  float s = (cb.x < 0.0 && ca.y < 0.0) ? -1.0 : 1.0;
  return s * sqrt(min(dot(ca, ca), dot(cb, cb)));
}
float sdStar5(vec2 p, float r, float rf) {
  const vec2 k1 = vec2(0.809016994375, -0.587785252292);
  const vec2 k2 = vec2(-k1.x, k1.y);
  p.x = abs(p.x);
  p -= 2.0 * max(dot(k1, p), 0.0) * k1;
  p -= 2.0 * max(dot(k2, p), 0.0) * k2;
  p.x = abs(p.x);
  p.y -= r;
  vec2 ba = rf * vec2(-k1.y, k1.x) - vec2(0, 1);
  float h = clamp(dot(p, ba) / dot(ba, ba), 0.0, r);
  return length(p - ba * h) * sign(p.y * ba.x - p.x * ba.y);
}
float smin(float a, float b, float k) {
  float h = clamp(0.5 + 0.5 * (b - a) / k, 0.0, 1.0);
  return mix(b, a, h) - k * h * (1.0 - h);
}
vec2 opU(vec2 a, vec2 b) { return a.x < b.x ? a : b; }

// ---- the figure, in its own units (head about 0.4 wide) ----
const float kScale = 1.25;
const vec3 kOffset = vec3(0.0, -0.205, 0.0);
const vec3 kEyeL = vec3(-0.08, 0.165, 0.152);
const vec3 kEyeR = vec3(0.08, 0.165, 0.152);
const float kEyeR0 = 0.05;

float jawDrop() { return uJaw * 0.075; }

vec2 figure(vec3 p, bool detail) {
  float jd = jawDrop();
  vec2 res = vec2(1e5, 0.0);

  // Head: a turned wooden cylinder with a nose, and a slot for the jaw.
  float face = sdRoundCyl(p - vec3(0, 0.10, 0), 0.205, 0.20, 0.06);
  face = smin(face, sdEllipsoid(p - vec3(0, 0.095, 0.232), vec3(0.044, 0.06, 0.052)), 0.03);
  // eyes bulge out of the face a little
  face = smin(face, sdSphere(p - kEyeL, kEyeR0 * 0.96), 0.012);
  face = smin(face, sdSphere(p - kEyeR, kEyeR0 * 0.96), 0.012);
  float slot = sdRoundBox(p - vec3(0, -0.10, 0.17), vec3(0.098, 0.078, 0.09), 0.008);
  face = max(face, -slot);
  float mouth = sdRoundBox(p - vec3(0, 0.004 - jd * 0.5, 0.2), vec3(0.084, 0.026 + jd * 0.5, 0.07), 0.01);
  face = max(face, -mouth);
  res = opU(res, vec2(face, M_SKIN));
  // the face's own eyes: painted on the bulges
  float eyes = min(sdSphere(p - kEyeL, kEyeR0), sdSphere(p - kEyeR, kEyeR0));
  res = opU(res, vec2(eyes, M_EYE));

  // inside of the mouth
  float cavity = sdRoundBox(p - vec3(0, -0.01 - jd * 0.5, 0.14), vec3(0.08, 0.03 + jd * 0.5, 0.02), 0.01);
  res = opU(res, vec2(cavity, M_MOUTH));

  // upper teeth
  {
    vec3 q = p - vec3(0, 0.012, 0.188);
    float cell = 0.0235;
    float idx = clamp(floor(q.x / cell + 0.5), -3.0, 3.0);
    q.x -= idx * cell;
    float t = sdRoundBox(q, vec3(0.0085, 0.013, 0.012), 0.0035);
    res = opU(res, vec2(t, M_TEETH));
  }

  // The jaw: the lever that cracks the nut, with lower teeth and the beard.
  vec3 j = p + vec3(0, jd, 0);
  float jaw = sdRoundBox(j - vec3(0, -0.10, 0.118), vec3(0.092, 0.072, 0.07), 0.012);
  res = opU(res, vec2(jaw, M_SKIN));
  {
    vec3 q = j - vec3(0, -0.018, 0.186);
    float cell = 0.0235;
    float idx = clamp(floor(q.x / cell + 0.5), -3.0, 3.0);
    q.x -= idx * cell;
    float t = sdRoundBox(q, vec3(0.0085, 0.011, 0.012), 0.0035);
    res = opU(res, vec2(t, M_TEETH));
  }
  // beard: hangs from the jaw and the cheeks, strands running down
  {
    float b = sdEllipsoid(j - vec3(0, -0.165, 0.105), vec3(0.2, 0.14, 0.13));
    b = smin(b, sdEllipsoid(j - vec3(0, -0.29, 0.06), vec3(0.12, 0.08, 0.1)), 0.06);
    b = max(b, -sdRoundBox(j - vec3(0, 0.0, 0.2), vec3(0.115, 0.048, 0.12), 0.02));  // keep the jaw's front clear
    float side = min(sdEllipsoid(p - vec3(-0.192, 0.03, 0.04), vec3(0.04, 0.16, 0.085)),
                     sdEllipsoid(p - vec3(0.192, 0.03, 0.04), vec3(0.04, 0.16, 0.085)));
    b = smin(b, side, 0.05);
    if (detail && b < 0.06) b -= 0.022 * fur(p + vec3(0, jd * step(-0.06, -p.y), 0), vec3(170.0, 26.0, 170.0)) - 0.006;
    res = opU(res, vec2(b * 0.75, M_FUR));
  }
  // moustache: two curling sweeps under the nose, strands running sideways
  {
    float m = 1e5;
    for (int s = -1; s <= 1; s += 2) {
      float sx = float(s);
      m = smin(m, sdCapsule2(p, vec3(0.0, 0.046, 0.245), vec3(sx * 0.085, 0.032, 0.228), 0.03, 0.024), 0.02);
      m = smin(m, sdCapsule2(p, vec3(sx * 0.085, 0.032, 0.228), vec3(sx * 0.155, 0.07, 0.175), 0.024, 0.012), 0.02);
      m = smin(m, sdCapsule2(p, vec3(sx * 0.155, 0.07, 0.175), vec3(sx * 0.15, 0.105, 0.16), 0.012, 0.006), 0.01);
    }
    if (detail && m < 0.05) m -= 0.011 * fur(p, vec3(28.0, 180.0, 120.0));
    res = opU(res, vec2(m * 0.8, M_FUR));
  }
  // bushy eyebrows
  {
    float e = min(sdCapsule2(p, vec3(-0.035, 0.232, 0.2), vec3(-0.135, 0.258, 0.165), 0.02, 0.014),
                  sdCapsule2(p, vec3(0.035, 0.232, 0.2), vec3(0.135, 0.258, 0.165), 0.02, 0.014));
    if (detail && e < 0.05) e -= 0.012 * fur(p, vec3(30.0, 150.0, 120.0));
    res = opU(res, vec2(e * 0.8, M_FUR));
  }
  // white hair puffing out under the hat at the sides and back
  {
    float h = sdEllipsoid(p - vec3(0, 0.235, -0.04), vec3(0.258, 0.095, 0.23));
    h = max(h, -(p.z - 0.07));
    if (detail && h < 0.06) h -= 0.02 * fur(p, vec3(150.0, 30.0, 150.0));
    res = opU(res, vec2(h * 0.75, M_FUR));
  }

  // The shako: black lacquer, gold bands, a gold plate with a star, a visor.
  {
    vec3 q = p - vec3(0, 0.47, 0);
    float hat = sdCappedCone(q, 0.17, 0.224, 0.252) - 0.006;
    res = opU(res, vec2(hat, M_BLACK));
    float band = max(sdCappedCone(q, 0.17, 0.234, 0.262) - 0.004, abs(q.y + 0.142) - 0.026);
    float rim = max(sdCappedCone(q, 0.17, 0.234, 0.262) - 0.006, abs(q.y - 0.158) - 0.014);
    float plate = sdEllipsoid(p - vec3(0, 0.475, 0.236), vec3(0.075, 0.088, 0.022));
    float star = max(sdStar5((p.xy - vec2(0, 0.478)), 0.052, 0.45) - 0.002, abs(p.z - 0.26) - 0.006);
    // gold cords looping across the front
    float cord = 1e5;
    for (int i = 0; i < 2; ++i) {
      float y0 = 0.385 + float(i) * 0.028;
      vec3 c = p - vec3(0, y0, 0);
      float sag = 0.035 * (1.0 - (c.x * c.x) / (0.24 * 0.24));
      cord = min(cord, sdTorusY(vec3(c.x, c.y + sag * smoothstep(-0.02, 0.1, c.z), c.z), 0.243, 0.0075));
    }
    cord = max(cord, -p.z + 0.02);
    float gold = min(min(band, rim), min(plate, min(star, cord)));
    res = opU(res, vec2(gold, M_GOLD));
    float visor = sdEllipsoid(p - vec3(0, 0.305, 0.14), vec3(0.25, 0.016, 0.21));
    visor = max(visor, -(p.z - 0.08));
    res = opU(res, vec2(visor, M_BLACK));
    // plume on a gold holder
    float holder = sdSphere(p - vec3(0, 0.645, 0.0), 0.036);
    res = opU(res, vec2(holder, M_GOLD));
    float plume = sdEllipsoid(p - vec3(0, 0.735, -0.005), vec3(0.085, 0.105, 0.085));
    if (detail && plume < 0.06) plume -= 0.02 * fur(p, vec3(140.0, 24.0, 140.0));
    res = opU(res, vec2(plume * 0.75, M_PLUME));
  }

  // The coat: red lacquer with gold frogging, buttons, a collar, epaulettes.
  {
    float coat = sdRoundBox(p - vec3(0, -0.52, -0.03), vec3(0.30, 0.13, 0.08), 0.13);
    res = opU(res, vec2(coat, M_COAT));
    float collar = sdRoundCyl(p - vec3(0, -0.27, 0.0), 0.17, 0.06, 0.02);
    res = opU(res, vec2(collar, M_BLACK));
    float gold = sdTorusY(p - vec3(0, -0.215, 0.0), 0.168, 0.011);
    for (int i = 0; i < 4; ++i) {
      float y = -0.43 - float(i) * 0.095;
      gold = min(gold, sdCapsule(p, vec3(-0.12, y, 0.2), vec3(0.12, y, 0.2), 0.011));
      gold = min(gold, sdCapsule(p, vec3(-0.12, y + 0.022, 0.198), vec3(-0.12, y - 0.022, 0.198), 0.009));
      gold = min(gold, sdCapsule(p, vec3(0.12, y + 0.022, 0.198), vec3(0.12, y - 0.022, 0.198), 0.009));
      gold = min(gold, sdSphere(p - vec3(-0.16, y, 0.196), 0.022));
      gold = min(gold, sdSphere(p - vec3(0.16, y, 0.196), 0.022));
    }
    for (int s = -1; s <= 1; s += 2) {
      vec3 e = p - vec3(float(s) * 0.355, -0.30, 0.0);
      gold = min(gold, sdEllipsoid(e, vec3(0.115, 0.032, 0.11)));
      // fringe hanging around the epaulette's edge
      float a = atan(e.z, e.x);
      float n = 26.0;
      float sector = 6.2831853 / n;
      float ia = floor(a / sector + 0.5);
      float aa = ia * sector;
      vec3 r = vec3(cos(aa) * e.x + sin(aa) * e.z, e.y, -sin(aa) * e.x + cos(aa) * e.z);
      float fr = sdCapsule(r, vec3(0.1, -0.02, 0.0), vec3(0.106, -0.1, 0.0), 0.008);
      gold = min(gold, fr);
    }
    res = opU(res, vec2(gold, M_GOLD));
  }
  return res;
}

vec2 map(vec3 p, bool detail) {
  // the gold badge: a rolled rim and a row of beads
  vec2 res = vec2(sdTorusZ(p, 0.925, 0.045), M_GOLD);
  {
    float a = atan(p.y, p.x);
    float n = 60.0, sector = 6.2831853 / n;
    float aa = floor(a / sector + 0.5) * sector;
    vec3 c = vec3(cos(aa) * 0.857, sin(aa) * 0.857, 0.0);
    res = opU(res, vec2(sdSphere(p - c, 0.016), M_GOLD));
    res = opU(res, vec2(sdTorusZ(p, 0.978, 0.011), M_GOLD));
  }
  // the bust, cut off by the badge
  vec3 f = (p - kOffset) / kScale;
  vec2 fig = figure(f, detail);
  fig.x *= kScale;
  fig.x = max(fig.x, length(p.xy) - 0.845);
  res = opU(res, fig);
  return res;
}

vec3 normalAt(vec3 p) {
  const vec2 k = vec2(1, -1);
  const float h = 0.0006;
  return normalize(k.xyy * map(p + k.xyy * h, true).x + k.yyx * map(p + k.yyx * h, true).x +
                   k.yxy * map(p + k.yxy * h, true).x + k.xxx * map(p + k.xxx * h, true).x);
}

float softShadow(vec3 ro, vec3 rd) {
  float res = 1.0, t = 0.004;
  for (int i = 0; i < 56; ++i) {
    float h = map(ro + rd * t, false).x;
    res = min(res, 10.0 * h / t);
    t += clamp(h, 0.004, 0.08);
    if (res < 0.002 || t > 2.0) break;
  }
  return clamp(res, 0.0, 1.0);
}

float occlusion(vec3 p, vec3 n) {
  float occ = 0.0, sca = 1.0;
  for (int i = 0; i < 6; ++i) {
    float h = 0.006 + 0.03 * float(i);
    float d = map(p + n * h, false).x;
    occ += (h - d) * sca;
    sca *= 0.8;
  }
  return clamp(1.0 - 2.2 * occ, 0.0, 1.0);
}

// Lights, and the studio they reflect.
const vec3 kKey = normalize(vec3(-0.55, 0.65, 0.75));
const vec3 kFill = normalize(vec3(0.75, 0.05, 0.6));
const vec3 kRim = normalize(vec3(0.6, 0.55, -0.55));
const vec3 kRim2 = normalize(vec3(-0.7, 0.2, -0.6));
vec3 env(vec3 d) {
  vec3 c = vec3(0.012, 0.011, 0.014);
  c += vec3(1.0, 0.92, 0.8) * 5.0 * smoothstep(0.86, 0.95, dot(d, kKey));        // big soft box
  c += vec3(0.6, 0.7, 0.95) * 1.5 * smoothstep(0.88, 0.97, dot(d, kFill));
  c += vec3(1.0, 0.85, 0.7) * 2.0 * smoothstep(0.75, 0.98, dot(d, normalize(vec3(0.2, 1.0, 0.25))));  // ceiling strip
  c += vec3(0.35, 0.18, 0.1) * 0.6 * smoothstep(0.0, -0.6, d.y);                   // warm floor bounce
  return c;
}

float fresnel(float f0, vec3 n, vec3 v) {
  return f0 + (1.0 - f0) * pow(1.0 - max(dot(n, v), 0.0), 5.0);
}

vec3 eyePaint(vec3 p, vec3 c) {
  // p: point on the eye, c: the eye's centre, in figure units
  vec3 e = p - c;
  vec2 a = e.xy / vec2(0.047, 0.028);
  float almond = length(a);
  vec3 skin = vec3(0.93, 0.74, 0.62);
  if (almond > 1.28) return skin;
  if (almond > 1.0 || (e.y > 0.0 && almond > 0.86)) return vec3(0.03, 0.025, 0.02);  // painted outline, heavier lid
  vec3 g = normalize(vec3(uEye * 0.42, 0.04, 1.0));
  float ang = acos(clamp(dot(normalize(e), g), -1.0, 1.0));
  vec3 white = vec3(0.95, 0.94, 0.9);
  if (ang > 0.43) return white;
  if (ang > 0.40) return vec3(0.05, 0.08, 0.15);  // iris ring
  if (ang < 0.17) return vec3(0.02, 0.02, 0.03);  // pupil
  float spokes = 0.75 + 0.25 * noise(vec3(atan(e.y, e.x) * 9.0, ang * 30.0, 1.0));
  return mix(vec3(0.12, 0.35, 0.7), vec3(0.3, 0.6, 0.9), (ang - 0.17) / 0.23) * spokes;
}

vec3 shade(vec3 p, vec3 rd, float m) {
  vec3 n = normalAt(p);
  vec3 v = -rd;
  vec3 f = (p - kOffset) / kScale;
  float occ = occlusion(p, n);
  float sh = softShadow(p + n * 0.003, kKey);
  float rough = 0.3;
  vec3 albedo = vec3(0.5);
  float spec = 0.0, coat = 0.0, metal = 0.0, sheen = 0.0;
  float specPow = 60.0;

  if (m == M_GOLD) {
    float brushed = 0.92 + 0.08 * noise(p * vec3(400.0, 400.0, 400.0));
    albedo = vec3(1.0, 0.72, 0.3) * brushed;
    metal = 1.0; specPow = 90.0;
  } else if (m == M_BLACK) {
    albedo = vec3(0.018, 0.018, 0.024); coat = 1.0; specPow = 260.0;
  } else if (m == M_RED || m == M_COAT) {
    albedo = vec3(0.42, 0.018, 0.026) * (0.94 + 0.06 * noise(p * 60.0)); coat = 0.6; specPow = 180.0;
  } else if (m == M_SKIN) {
    albedo = vec3(0.9, 0.6, 0.44);
    // rosy cheeks, a red nose tip, red lips round the mouth
    float cheek = exp(-dot(f.xy - vec2(-0.13, 0.112), f.xy - vec2(-0.13, 0.112)) / 0.0011) +
                  exp(-dot(f.xy - vec2(0.13, 0.112), f.xy - vec2(0.13, 0.112)) / 0.0011);
    float nose = exp(-dot(f - vec3(0, 0.085, 0.282), f - vec3(0, 0.085, 0.282)) / 0.0016);
    albedo = mix(albedo, vec3(0.86, 0.3, 0.28), clamp(cheek * 0.8 + nose * 0.95, 0.0, 1.0));
    float jd = jawDrop();
    float lipTop = abs(f.y - 0.04) < 0.011 && abs(f.x) < 0.098 && f.z > 0.15 ? 1.0 : 0.0;
    float lipLow = abs(f.y + 0.036 + jd) < 0.011 && abs(f.x) < 0.094 && f.z > 0.15 ? 1.0 : 0.0;
    albedo = mix(albedo, vec3(0.62, 0.06, 0.07), max(lipTop, lipLow));
    coat = 0.45; specPow = 90.0;
  } else if (m == M_EYE) {
    vec3 c = f.x < 0.0 ? kEyeL : kEyeR;
    albedo = eyePaint(f, c);
    coat = 1.0; specPow = 400.0;
  } else if (m == M_FUR || m == M_PLUME) {
    float strands = fur(f, vec3(170.0, 26.0, 170.0));
    albedo = (m == M_FUR ? vec3(0.93, 0.91, 0.87) : vec3(0.62, 0.025, 0.035)) * (0.62 + 0.45 * strands);
    sheen = 1.0;
  } else if (m == M_TEETH) {
    albedo = vec3(1.0, 0.98, 0.93) * 1.25; coat = 0.8; specPow = 120.0;
  } else if (m == M_MOUTH) {
    albedo = vec3(0.16, 0.012, 0.015);
  }

  vec3 col = vec3(0.0);
  vec3 lights[4];
  vec3 colours[4];
  lights[0] = kKey;  colours[0] = vec3(1.0, 0.9, 0.76) * 2.0 * sh;
  lights[1] = kFill; colours[1] = vec3(0.55, 0.65, 0.9) * 0.55;
  lights[2] = kRim;  colours[2] = vec3(1.0, 0.85, 0.65) * 1.6;
  lights[3] = kRim2; colours[3] = vec3(0.6, 0.7, 1.0) * 1.0;
  for (int i = 0; i < 4; ++i) {
    vec3 l = lights[i];
    vec3 h = normalize(l + v);
    float ndl = dot(n, l);
    float diff = sheen > 0.0 ? clamp((ndl + 0.45) / 1.45, 0.0, 1.0) : max(ndl, 0.0);
    float s = pow(max(dot(n, h), 0.0), specPow) * (specPow + 8.0) / 25.0;
    if (metal > 0.0) {
      col += colours[i] * albedo * (0.12 * diff + s * 0.9 * max(ndl, 0.0));
    } else {
      col += colours[i] * albedo * diff;
      col += colours[i] * s * max(ndl, 0.0) * (coat * fresnel(0.06, n, v) * 1.8 + sheen * 0.05);
    }
    if (sheen > 0.0) col += colours[i] * albedo * 0.35 * pow(1.0 - max(dot(n, v), 0.0), 3.0) * max(ndl + 0.3, 0.0);
  }
  // ambient and reflections
  vec3 r = reflect(rd, n);
  float rsh = 0.4 + 0.6 * occ;
  if (metal > 0.0) {
    col += env(r) * albedo * fresnel(0.75, n, v) * rsh * 0.9;
    col += albedo * 0.05 * occ;
  } else {
    col += albedo * vec3(0.12, 0.11, 0.13) * occ;
    col += env(r) * coat * fresnel(0.05, n, v) * rsh;
  }
  return col * mix(0.55, 1.0, occ);
}

vec3 aces(vec3 x) {
  return clamp((x * (2.51 * x + 0.03)) / (x * (2.43 * x + 0.59) + 0.14), 0.0, 1.0);
}

void main() {
  vec2 uv = (2.0 * gl_FragCoord.xy - uRes) / uRes.y;
  vec3 ro = vec3(0.0, 0.0, 4.2);
  vec3 rd = normalize(vec3(uv * 0.245, -1.0));
  vec3 col = vec3(0.0);
  float t = 3.0;
  float hit = -1.0;
  // skip straight to the badge's depth, then march
  for (int i = 0; i < 220; ++i) {
    vec3 p = ro + rd * t;
    vec2 h = map(p, true);
    if (h.x < 0.0004 * t) { hit = h.y; break; }
    t += h.x * 0.8;
    if (t > 5.2) break;
  }
  if (hit > 0.0) col = shade(ro + rd * t, rd, hit);
  col = aces(col * 0.85);
  col = pow(col, vec3(1.0 / 2.2));
  outColor = vec4(col, 1.0);
}
