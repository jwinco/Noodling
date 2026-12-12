const { chromium } = require('playwright');
(async () => {
  const b = await chromium.launch(); const p = await b.newPage();
  await p.goto('file://' + process.argv[2]); await p.waitForTimeout(500);
  await p.pdf({ path: process.argv[3], format: 'Letter', printBackground: true, margin: {top:0,bottom:0,left:0,right:0} });
  await p.screenshot({ path: process.argv[4], fullPage: true });
  await b.close();
})();
