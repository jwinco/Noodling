#!/usr/bin/env python3
"""Makes the Kids Puck website's Updates page from kids-puck/CHANGELOG.md.

A copy of the Party Puck's m5-stopwatch/tools/make-updates-page.py (copied,
not shared, as the kids-puck rules ask), with the Kids Puck's title, words
and buttons. GitHub's website job runs it on every push to main and puts
the page at /kids/updates/, so it always matches the changelog and never
needs editing by hand (the owner asked for it, 22 December 2026).

    python3 tools/make-updates-page.py CHANGELOG.md /some/folder/index.html

Run it from kids-puck/ to look at the page locally. The page is not
committed: the website job writes it into m5-stopwatch/web/kids/updates/.

It reads only the plain Markdown the changelog uses: "## Update N - date:
title" sections, paragraphs, "- " lists (indented ones nested), tables,
**bold**, `code`, [links](...) and "---" between updates.
"""
import html
import re
import sys

REPO = 'https://github.com/jwinco/Noodling'


def inline(text):
    """Bold, code and links in one line of already-split text."""
    out = []
    # Code first, so nothing inside backticks is touched.
    for i, part in enumerate(re.split(r'`([^`]*)`', text)):
        if i % 2:
            out.append('<code>' + html.escape(part) + '</code>')
            continue
        part = html.escape(part, quote=False)
        part = re.sub(r'\*\*(.+?)\*\*', r'<b>\1</b>', part)
        part = re.sub(r'(?<![\w*])\*(?!\s)(.+?)(?<!\s)\*(?![\w*])', r'<i>\1</i>', part)

        def link(m):
            label, url = m.group(1), html.unescape(m.group(2))
            if url.endswith('.md') and not url.startswith('http'):
                url = REPO + '/blob/main/kids-puck/' + url
            return '<a href="' + html.escape(url) + '">' + label + '</a>'

        part = re.sub(r'\[([^\]]+)\]\(([^)\s]+)\)', link, part)
        out.append(part)
    return ''.join(out)


def blocks(lines):
    """Markdown lines of one section to HTML."""
    out = []
    para = []
    stack = []  # open lists' indents

    def flush_para():
        if para:
            out.append('<p>' + inline(' '.join(para)) + '</p>')
            para.clear()

    def close_lists(to=-1):
        while stack and stack[-1] > to:
            stack.pop()
            out.append('</li></ul>')

    i = 0
    while i < len(lines):
        line = lines[i].rstrip()
        if not line.strip():
            flush_para()
            i += 1
            continue
        if line.startswith('|'):
            flush_para()
            close_lists()
            rows = []
            while i < len(lines) and lines[i].startswith('|'):
                cells = [c.strip() for c in lines[i].strip().strip('|').split('|')]
                if not all(re.fullmatch(r':?-+:?', c) for c in cells):
                    rows.append(cells)
                i += 1
            table = ['<div class="table"><table>']
            for r, cells in enumerate(rows):
                tag = 'th' if r == 0 else 'td'
                table.append('<tr>' + ''.join(f'<{tag}>{inline(c)}</{tag}>' for c in cells) + '</tr>')
            out.append(''.join(table) + '</table></div>')
            continue
        m = re.match(r'^(\s*)[-*] (.*)$', line)
        if m:
            flush_para()
            indent = len(m.group(1))
            if stack and indent > stack[-1]:
                out.append('<ul><li>')
                stack.append(indent)
            elif stack and indent == stack[-1]:
                out.append('</li><li>')
            else:
                close_lists(indent)
                if stack and stack[-1] == indent:
                    out.append('</li><li>')
                else:
                    out.append('<ul><li>')
                    stack.append(indent)
            item = [m.group(2)]
            i += 1
            # Continuation lines: indented further than the bullet, not a new bullet.
            while i < len(lines):
                nxt = lines[i].rstrip()
                if not nxt.strip() or re.match(r'^\s*[-*] ', nxt) or nxt.startswith('|'):
                    break
                if len(nxt) - len(nxt.lstrip()) <= indent and stack:
                    break
                item.append(nxt.strip())
                i += 1
            out.append(inline(' '.join(item)))
            continue
        if stack and line.startswith(' '):
            # A loose continuation after a blank line inside a list item.
            out.append(' ' + inline(line.strip()))
            i += 1
            continue
        close_lists()
        para.append(line.strip())
        i += 1
    flush_para()
    close_lists()
    return '\n'.join(out)


def main(src, dst):
    text = open(src, encoding='utf-8').read()
    parts = re.split(r'^## ', text, flags=re.M)
    intro = parts[0]
    sections = []
    for part in parts[1:]:
        head, _, body = part.partition('\n')
        body = re.sub(r'^---\s*$', '', body, flags=re.M).strip('\n')
        m = re.match(r'Update (\d+) - ([^:]+): (.+)$', head.strip())
        other = re.match(r'(.+?) - (\d{1,2} \w+ \d{4}): (.+)$', head.strip())
        if m:
            number, date, title = m.groups()
            name = 'Update ' + number
        elif other:
            # A note between updates, like "Install pages - 22 December 2026: ...".
            name, date, title = other.groups()
            number = ''
        else:
            number, date, title, name = '', '', head.strip(), ''
        sections.append((number, name, date, title, body))

    cards = []
    for n, (number, name, date, title, body) in enumerate(sections):
        anchor = f' id="update-{number}"' if number else ''
        opened = ' open' if n < 3 else ''
        cards.append(
            f'<details{anchor}{opened}><summary><span class="num">{html.escape(name)}</span>'
            f'<span class="title">{inline(title[:1].upper() + title[1:])}</span><span class="date">{html.escape(date)}</span></summary>'
            f'<div class="body">{blocks(body.splitlines())}</div></details>')
    latest = next((s[0] for s in sections if s[0]), '')

    page = f'''<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Kids Puck updates</title>
<style>
  :root {{ color-scheme: dark; }}
  body {{ margin: 0 auto; max-width: 760px; padding: 20px; font: 17px/1.55 system-ui, sans-serif; background: #0b0b16; color: #eee; }}
  h1 {{ color: #ff78c8; margin-bottom: 4px; }}
  a {{ color: #5cc8ff; }}
  .note {{ color: #aab; font-size: 15px; }}
  .tools {{ display: flex; gap: 10px; flex-wrap: wrap; margin: 14px 0; }}
  .tools a, .tools button {{ padding: 10px 14px; border-radius: 12px; border: 0; background: #16162a; color: #5cc8ff;
    font: 600 15px system-ui, sans-serif; text-decoration: none; cursor: pointer; }}
  details {{ margin: 10px 0; border-radius: 14px; background: #16162a; }}
  summary {{ padding: 14px 16px; cursor: pointer; display: flex; flex-wrap: wrap; gap: 4px 12px; align-items: baseline; }}
  summary::marker {{ color: #ff78c8; }}
  .num {{ color: #ff78c8; font-weight: 700; }}
  .title {{ font-weight: 600; flex: 1 1 260px; }}
  .date {{ color: #aab; font-size: 14px; }}
  .body {{ padding: 0 18px 12px; border-top: 1px solid #262640; }}
  .body b {{ color: #fff; }}
  .body p > b:only-child {{ display: block; margin-top: 10px; color: #5cc8ff; }}
  ul {{ padding-left: 22px; margin: 6px 0; }}
  li {{ margin: 4px 0; }}
  code {{ background: #0b0b16; padding: 1px 5px; border-radius: 6px; font-size: 14px; color: #ffd27a; word-break: break-word; }}
  .table {{ overflow-x: auto; }}
  table {{ border-collapse: collapse; font-size: 15px; margin: 8px 0; }}
  th, td {{ border: 1px solid #333355; padding: 4px 8px; text-align: left; }}
</style>
</head>
<body>
<h1>Kids Puck updates</h1>
<p class="note">Everything new on Bjorn's and Artemis's watches, newest first{f", up to update {latest}" if latest else ""}.
  Tap one to open it. Made from the project's
  <a href="{REPO}/blob/main/kids-puck/CHANGELOG.md">CHANGELOG.md</a> each time it changes.</p>
<div class="tools">
  <a href="../">Put it on a watch</a>
  <a href="../Kids-Puck-Guide.pdf">The guide (PDF)</a>
  <a href="../phone/">Grown-ups' phone page</a>
  <button type="button" id="all">Open all</button>
</div>
{chr(10).join(cards)}
<p class="note">The Kids Puck, by way of the Boise B14 Party Puck, built on Justin Belcher's Stopwatch firmware (github.com/jkbelcher/Stopwatch, MIT licence).</p>
<script>
  // Open all / Close all, and open the update named in the address (#update-58).
  const all = document.getElementById('all');
  all.onclick = () => {{
    const open = all.textContent === 'Open all';
    document.querySelectorAll('details').forEach((d) => {{ d.open = open; }});
    all.textContent = open ? 'Close all' : 'Open all';
  }};
  function openHash() {{
    const target = location.hash && document.getElementById(location.hash.slice(1));
    if (target && target.tagName === 'DETAILS') {{ target.open = true; target.scrollIntoView(); }}
  }}
  openHash();
  window.addEventListener('hashchange', openHash);
</script>
</body>
</html>
'''
    open(dst, 'w', encoding='utf-8').write(page)
    print(f'{dst}: {len(sections)} sections, latest update {latest}')


if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2])
