// Renders the Nutcracker Badge (nutcracker.frag) in headless Chromium.
// Usage: node render.js <out.png> [jaw 0..1] [eye -1..1] [size]
// The picture is drawn in strips (so a slow software GPU never times out)
// at twice the watch's size; make-art.py shrinks it to 466 x 466.
const fs = require('fs');
const path = require('path');
const { chromium } = require('playwright');

const [out, jaw = '0', eye = '0', size = '932'] = process.argv.slice(2);
const frag = fs.readFileSync(path.join(__dirname, 'nutcracker.frag'), 'utf8');

(async () => {
  const browser = await chromium.launch({ args: ['--use-angle=swiftshader', '--enable-unsafe-swiftshader', '--ignore-gpu-blocklist'] });
  const page = await browser.newPage();
  page.on('console', (m) => console.log('page:', m.text()));
  const data = await page.evaluate(async ({ frag, jaw, eye, size }) => {
    const c = document.createElement('canvas');
    c.width = c.height = size;
    const gl = c.getContext('webgl2', { preserveDrawingBuffer: true });
    const vs = `#version 300 es
in vec2 p; void main() { gl_Position = vec4(p, 0.0, 1.0); }`;
    const sh = (type, src) => {
      const s = gl.createShader(type);
      gl.shaderSource(s, src);
      gl.compileShader(s);
      if (!gl.getShaderParameter(s, gl.COMPILE_STATUS)) throw new Error(gl.getShaderInfoLog(s));
      return s;
    };
    const prog = gl.createProgram();
    gl.attachShader(prog, sh(gl.VERTEX_SHADER, vs));
    gl.attachShader(prog, sh(gl.FRAGMENT_SHADER, frag));
    gl.linkProgram(prog);
    if (!gl.getProgramParameter(prog, gl.LINK_STATUS)) throw new Error(gl.getProgramInfoLog(prog));
    gl.useProgram(prog);
    const buf = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, buf);
    gl.bufferData(gl.ARRAY_BUFFER, new Float32Array([-1, -1, 3, -1, -1, 3]), gl.STATIC_DRAW);
    const loc = gl.getAttribLocation(prog, 'p');
    gl.enableVertexAttribArray(loc);
    gl.vertexAttribPointer(loc, 2, gl.FLOAT, false, 0, 0);
    gl.uniform2f(gl.getUniformLocation(prog, 'uRes'), size, size);
    gl.uniform1f(gl.getUniformLocation(prog, 'uJaw'), jaw);
    gl.uniform1f(gl.getUniformLocation(prog, 'uEye'), eye);
    gl.viewport(0, 0, size, size);
    gl.enable(gl.SCISSOR_TEST);
    const strip = 24;
    const pixels = new Uint8Array(size * size * 4);
    for (let y = 0; y < size; y += strip) {
      gl.scissor(0, y, size, strip);
      gl.drawArrays(gl.TRIANGLES, 0, 3);
      gl.readPixels(0, y, size, Math.min(strip, size - y), gl.RGBA, gl.UNSIGNED_BYTE, pixels.subarray(y * size * 4));
      await new Promise((r) => setTimeout(r, 0));
    }
    // flip into a canvas for PNG output
    const o = document.createElement('canvas');
    o.width = o.height = size;
    const ctx = o.getContext('2d');
    const img = ctx.createImageData(size, size);
    for (let y = 0; y < size; ++y) img.data.set(pixels.subarray((size - 1 - y) * size * 4, (size - y) * size * 4), y * size * 4);
    ctx.putImageData(img, 0, 0);
    return o.toDataURL('image/png');
  }, { frag, jaw: +jaw, eye: +eye, size: +size });
  fs.writeFileSync(out, Buffer.from(data.split(',')[1], 'base64'));
  await browser.close();
})().catch((e) => { console.error(e.message); process.exit(1); });
