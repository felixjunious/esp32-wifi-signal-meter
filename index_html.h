#pragma once

const char INDEX_HTML[] = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>WiFi Signal Meter</title>
  <style>
    :root {
      color-scheme: light dark;
      --bg: #f6f6f4; --card: #ffffff; --text: #1d1d1b;
      --muted: #6b6b66; --border: #e2e2dd; --accent: #2f6fe4;
    }
    @media (prefers-color-scheme: dark) {
      :root {
        --bg: #161615; --card: #20201f; --text: #ececea;
        --muted: #9a9a95; --border: #33332f; --accent: #6b9bf2;
      }
    }
    * { box-sizing: border-box; }
    body {
      margin: 0; padding: 24px 16px;
      font-family: system-ui, -apple-system, sans-serif;
      background: var(--bg); color: var(--text);
      display: flex; justify-content: center;
    }
    main { width: 100%; max-width: 420px; }
    h1 { font-size: 1.25rem; font-weight: 600; margin: 0 0 16px; }
    .card {
      background: var(--card); border: 1px solid var(--border);
      border-radius: 14px; padding: 20px; margin-bottom: 12px;
    }
    .label { font-size: 0.85rem; color: var(--muted); margin: 0 0 4px; }
    .value { font-size: 1.5rem; font-weight: 600; margin: 0; }
    .big { font-size: 3rem; line-height: 1.1; }
    .unit { font-size: 1rem; color: var(--muted); font-weight: 400; }
    .quality { margin: 6px 0 0; color: var(--muted); }
    .chart { position: relative; margin-top: 8px; }
    .chart svg { display: block; width: 100%; height: 120px; }
    .grid { stroke: var(--border); stroke-width: 1; stroke-dasharray: 3 3; }
    .line { fill: none; stroke: var(--accent); stroke-width: 2;
            stroke-linejoin: round; stroke-linecap: round; }
    .axis { display: flex; justify-content: space-between;
            font-size: 0.75rem; color: var(--muted); margin-top: 4px; }
    .buttons { display: flex; gap: 10px; }
    .buttons a {
      flex: 1; text-align: center; text-decoration: none;
      padding: 14px; border-radius: 10px; font-weight: 600;
      border: 1px solid var(--border); color: var(--text); background: var(--card);
    }
    .buttons a.on { background: var(--accent); border-color: var(--accent); color: #fff; }
  </style>
</head>
<body>
  <main>
    <h1>WiFi Signal Meter</h1>

    <div class="card">
      <p class="label">Signal strength</p>
      <p class="value big"><span id="rssi">...</span> <span class="unit">dBm</span></p>
      <p class="quality" id="quality">&nbsp;</p>
    </div>

    <div class="card">
      <p class="label">Last 2 minutes (-30 dBm top, -90 dBm bottom)</p>
      <div class="chart">
        <svg viewBox="0 0 300 100" preserveAspectRatio="none">
          <line class="grid" x1="0" x2="300" y1="33" y2="33" vector-effect="non-scaling-stroke"/>
          <line class="grid" x1="0" x2="300" y1="67" y2="67" vector-effect="non-scaling-stroke"/>
          <polyline id="line" class="line" points="" vector-effect="non-scaling-stroke"/>
        </svg>
      </div>
      <div class="axis"><span>2 min ago</span><span>now</span></div>
    </div>

    <div class="card">
      <p class="label">Meter</p>
      <p class="value" id="meter">...</p>
    </div>

    <div class="buttons">
      <a href="/on" class="on">Turn ON</a>
      <a href="/off">Turn OFF</a>
    </div>
  </main>

  <script>
    const SLOTS = 60;            // same as HISTORY_SIZE on the ESP32
    const TOP = -30, BOTTOM = -90;

    function quality(rssi) {
      if (rssi >= -50) return 'Excellent';
      if (rssi >= -67) return 'Good';
      if (rssi >= -80) return 'Weak';
      return 'Very weak';
    }

    function drawHistory(values) {
      const points = values.map((rssi, i) => {
        const clamped = Math.min(TOP, Math.max(BOTTOM, rssi));
        const x = (SLOTS - values.length + i) / (SLOTS - 1) * 300;
        const y = (TOP - clamped) / (TOP - BOTTOM) * 100;
        return x.toFixed(1) + ',' + y.toFixed(1);
      });
      document.getElementById('line').setAttribute('points', points.join(' '));
    }

    async function update() {
      try {
        const status = await (await fetch('/status')).json();
        document.getElementById('meter').textContent = status.meterOn ? 'ON' : 'OFF';
        document.getElementById('rssi').textContent = status.rssi;
        document.getElementById('quality').textContent = quality(status.rssi);

        const history = await (await fetch('/history')).json();
        drawHistory(history);
      } catch (e) {
        // the board may be restarting; try again next time
      }
    }

    update();                    // fill in the values straight away
    setInterval(update, 2000);   // then every 2 seconds
  </script>
</body>
</html>
)rawliteral";