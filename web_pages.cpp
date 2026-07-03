#include "web_pages.h"

// ── index.html ──────────────────────────────────────────────────────────────
const char PAGE_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en" data-theme="dark">
<head>
  <meta charset="UTF-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1.0, viewport-fit=cover" />
  <meta name="mobile-web-app-capable" content="yes" />
  <meta name="apple-mobile-web-app-capable" content="yes" />
  <meta name="apple-mobile-web-app-status-bar-style" content="black-translucent" />
  <title>EECE | Faculty Clock</title>
  <link rel="stylesheet" href="style.css" />
  <script>
    (function() {
      var t = localStorage.getItem('clockTheme');
      if (t === 'light' || t === 'dark') {
        document.documentElement.setAttribute('data-theme', t);
      }
    })();
  </script>
</head>
<body>

<div class="app">

  <header class="topbar">
    <div>
      <span class="eyebrow brand-dim">Smart Academic</span>
      <span class="eyebrow brand">Faculty Clock</span>
    </div>
    <button class="icon-btn" id="themeToggle" aria-label="Toggle theme">
      <span id="themeIcon">&#9789;</span>
    </button>
  </header>

  <main>

    <!-- VIEW: CLOCK (dashboard) -->
    <section class="view is-active" id="view-clock">

      <div class="panel hero-panel">
        <canvas id="clockCanvas" width="320" height="56" aria-label="Clock display"></canvas>
        <div class="hero-meta">
          <span id="ampmLabel" class="ampm">AM</span>
          <span class="meta-divider">&middot;</span>
          <span id="dateLabel">&mdash;</span>
        </div>
      </div>

      <div class="grid-2">
        <div class="panel stat-panel">
          <span class="eyebrow">Temperature</span>
          <div class="stat-row">
            <span class="stat-value" id="tempValue">--</span>
            <span class="stat-unit">&deg;C</span>
          </div>
        </div>
        <div class="panel stat-panel">
          <span class="eyebrow">Humidity</span>
          <div class="stat-row">
            <span class="stat-value" id="humValue">--</span>
            <span class="stat-unit">%</span>
          </div>
        </div>
      </div>

      <div class="status-row">
        <span class="status-dot is-connecting" id="statusDot"></span>
        <span id="statusText">Connecting&hellip;</span>
      </div>

    </section>

    <!-- VIEW: SEMESTER -->
    <section class="view" id="view-semester">

      <div class="panel matrix-preview-panel">
        <span class="eyebrow">Matrix Preview &mdash; Academic Week</span>
        <div class="matrix-frame">
          <canvas id="semPreviewCanvas" width="256" height="128" aria-label="Matrix preview"></canvas>
        </div>
      </div>

      <div class="panel week-panel" id="weekPanel">
        <span class="eyebrow">Academic Week</span>
        <div id="weekConfigured" hidden>
          <div class="week-display" id="weekDisplay">WEEK &mdash;</div>
          <div class="week-track" id="weekTrack"></div>
        </div>
        <div id="weekUnconfigured" class="week-empty">
          <p>No term start date set. Configure it below.</p>
        </div>
      </div>

      <div class="panel">
        <span class="eyebrow">Term Length</span>
        <p class="hint">Choose the academic calendar this term follows.</p>
        <div class="pill-toggle" id="weeksPillToggle" role="tablist" aria-label="Term length">
          <input type="checkbox" id="termWeeksSwitch" class="pill-toggle-input" />
          <label for="termWeeksSwitch" class="pill-toggle-track">
            <span class="pill-toggle-thumb"></span>
            <span class="pill-toggle-opt pill-toggle-opt-left">11 Weeks<br><small>Quarterm</small></span>
            <span class="pill-toggle-opt pill-toggle-opt-right">14 Weeks<br><small>Trimester</small></span>
          </label>
        </div>
      </div>

      <div class="panel">
        <span class="eyebrow">Term Start Date</span>
        <p class="hint">Set the first day of Week 1. The device calculates the current academic week automatically.</p>
        <div class="field">
          <label class="field-label" for="termStartInput">Start date</label>
          <input type="date" id="termStartInput" />
        </div>
        <button class="btn btn-primary" id="saveTermBtn">Save Term Start</button>
        <span class="hint hint-small" id="termSavedHint"></span>
      </div>

      <div class="panel">
        <span class="eyebrow">Holiday Calendar Sync</span>
        <p class="hint">
          Holidays are independent of your term dates &mdash; no "start of
          term" event needed. Middleman sync: while your phone has internet,
          fetch a public holiday calendar and cache it here. The next time
          you connect to the clock's Wi&#8209;Fi, push the cached list to the
          ESP32 &mdash; no internet needed on the clock itself. On a holiday,
          the matrix replaces "Wk #" and the temperature with a scrolling
          holiday title.
        </p>
        <div class="field">
          <label class="field-label" for="calSyncUrl">Public Google Calendar (iCal) URL</label>
          <input type="text" id="calSyncUrl" class="field input" placeholder="https://calendar.google.com/calendar/ical/..." />
        </div>
        <button class="btn btn-ghost btn-wide" id="calFetchBtn">1. Fetch &amp; Cache (needs internet)</button>
        <span class="hint hint-small" id="calFetchStatus"></span>
        <button class="btn btn-primary btn-wide" id="calPushBtn" style="margin-top:10px;">2. Push Cached Holidays to Clock</button>
        <span class="hint hint-small" id="calPushStatus"></span>
      </div>

    </section>

    <!-- VIEW: FUNCTION (marquee / announcements) -->
    <section class="view" id="view-function">

      <div class="panel matrix-preview-panel">
        <span class="eyebrow">Matrix Preview &mdash; Announcement</span>
        <div class="matrix-frame">
          <canvas id="funcPreviewCanvas" width="256" height="128" aria-label="Matrix preview"></canvas>
        </div>
        <p class="hint hint-small">While active, the marquee replaces every other clock element and scrolls alone across the center row.</p>
      </div>

      <div class="panel">
        <span class="eyebrow">Flash Announcement</span>
        <p class="hint">Send a scrolling message to the LED matrix. The clock resumes automatically when the timer ends.</p>
        <div class="field">
          <label class="field-label" for="announceInput">Message (max 80 characters)</label>
          <textarea id="announceInput" class="field input announce-textarea" maxlength="80"
                    placeholder="e.g. No classes today" rows="3"></textarea>
        </div>
        <div class="field">
          <label class="field-label" for="announceDuration">Duration (seconds, 5 &ndash; 120)</label>
          <input type="number" id="announceDuration" class="field input announce-dur" min="5" max="120" value="30" />
        </div>
        <button class="btn btn-primary btn-announce" id="sendAnnounceBtn">Send to Matrix</button>
        <span class="hint hint-small" id="announceHint"></span>
      </div>

    </section>

    <!-- VIEW: ALARM -->
    <section class="view" id="view-alarm">

      <div class="panel">
        <span class="eyebrow">Ring Schedules</span>
        <p class="hint">Each alarm rings the DFPlayer's tone for 10 seconds through the speaker.</p>
        <div id="alarmListEmpty" class="hint hint-small">No alarms yet — add one below.</div>
        <div id="alarmList"></div>
      </div>

      <div class="panel">
        <span class="eyebrow">Add Alarm</span>
        <div class="field-row">
          <div class="field">
            <label class="field-label" for="alarmHour">Hour (0&ndash;23)</label>
            <input type="number" id="alarmHour" class="field input" min="0" max="23" value="7" />
          </div>
          <div class="field">
            <label class="field-label" for="alarmMinute">Minute (0&ndash;59)</label>
            <input type="number" id="alarmMinute" class="field input" min="0" max="59" value="30" />
          </div>
          <div class="field">
            <label class="field-label" for="alarmDuration">Ring for (sec)</label>
            <input type="number" id="alarmDuration" class="field input" min="1" max="60" value="10" />
          </div>
        </div>
        <div class="field">
          <label class="field-label">Repeat on</label>
          <div class="alarm-day-row" id="alarmDayRow">
            <button type="button" class="alarm-day-chip" data-day="0">S</button>
            <button type="button" class="alarm-day-chip" data-day="1">M</button>
            <button type="button" class="alarm-day-chip" data-day="2">T</button>
            <button type="button" class="alarm-day-chip" data-day="3">W</button>
            <button type="button" class="alarm-day-chip" data-day="4">T</button>
            <button type="button" class="alarm-day-chip" data-day="5">F</button>
            <button type="button" class="alarm-day-chip" data-day="6">S</button>
          </div>
          <span class="hint hint-small">None selected = rings every day.</span>
        </div>
        <button class="btn btn-primary btn-wide" id="addAlarmBtn">Add Alarm</button>
        <span class="hint hint-small" id="alarmSaveHint"></span>
      </div>

      <div class="panel">
        <span class="eyebrow">Test Tone</span>
        <p class="hint">Ring the DFPlayer right now, for the duration below.</p>
        <div class="field-row">
          <div class="field">
            <label class="field-label" for="testDuration">Seconds</label>
            <input type="number" id="testDuration" class="field input" min="1" max="60" value="10" />
          </div>
        </div>
        <button class="btn btn-ghost" id="testAlarmBtn">Ring Now</button>
        <button class="btn btn-ghost" id="stopAlarmBtn">Stop</button>
      </div>

    </section>

    <!-- VIEW: SETTINGS -->
    <section class="view" id="view-settings">

      <div class="panel">
        <span class="eyebrow">Clock Sync</span>
        <p class="hint">Push this phone's current time to the ESP32. Use this if the RTC lost power or drifted.</p>
        <button class="btn btn-primary" id="syncTimeBtn">Sync with Phone Time</button>
        <span class="hint hint-small" id="lastSyncHint"></span>
      </div>

      <div class="panel">
        <span class="eyebrow">Display</span>
        <label class="switch-row">
          <span>Dark mode</span>
          <input type="checkbox" id="darkModeSwitch" checked />
          <span class="switch-track"><span class="switch-thumb"></span></span>
        </label>
      </div>

      <div class="panel fan-panel">
        <span class="eyebrow">Fan Status</span>
        <div class="fan-row">
          <span class="fan-state" id="fanStateLabel">OFF</span>
          <span class="fan-mode" id="fanModeLabel">AUTO</span>
        </div>
      </div>

      <div class="panel">
        <span class="eyebrow">Fan Control</span>
        <p class="hint">Override the automatic 30 &deg;C hysteresis, or return to auto. Driven via PWM (25&nbsp;kHz) for reliable brushless startup.</p>
        <div class="fan-btn-row">
          <button class="btn btn-toggle" id="fanAutoBtn">Auto</button>
          <button class="btn btn-toggle" id="fanOnBtn">Force On</button>
          <button class="btn btn-toggle" id="fanOffBtn">Force Off</button>
        </div>
      </div>

      <div class="panel">
        <span class="eyebrow">Alarm Volume</span>
        <p class="hint">DFPlayer Mini speaker volume (0&ndash;30).</p>
        <div class="volume-row">
          <input type="range" id="alarmVolumeSlider" min="0" max="30" value="22" />
          <span class="volume-value" id="alarmVolumeValue">22</span>
        </div>
      </div>

    </section>

  </main>
</div>

<nav class="tabbar" role="tablist">
  <button class="tab is-active" data-view="clock" role="tab" aria-selected="true">
    <span class="tab-icon">&#128336;</span>
    <span>Clock</span>
  </button>
  <button class="tab" data-view="semester" role="tab" aria-selected="false">
    <span class="tab-icon">&#128197;</span>
    <span>Semester</span>
  </button>
  <button class="tab" data-view="function" role="tab" aria-selected="false">
    <span class="tab-icon">&#128172;</span>
    <span>Function</span>
  </button>
  <button class="tab" data-view="alarm" role="tab" aria-selected="false">
    <span class="tab-icon">&#128276;</span>
    <span>Alarm</span>
  </button>
  <button class="tab" data-view="settings" role="tab" aria-selected="false">
    <span class="tab-icon">&#9881;&#65039;</span>
    <span>Settings</span>
  </button>
</nav>

<div class="toast" id="toast" role="status" aria-live="polite"></div>

<script src="script.js"></script>
</body>
</html>
)rawliteral";

// ── style.css ────────────────────────────────────────────────────────────────
const char PAGE_CSS[] PROGMEM = R"rawliteral(
* { box-sizing: border-box; }
html, body { margin: 0; padding: 0; }

:root {
  --font-display: ui-monospace, "SF Mono", "Cascadia Mono", "JetBrains Mono", "Roboto Mono", Consolas, monospace;
  --font-body: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, system-ui, sans-serif;
  --radius: 6px;
  --gap: 14px;
}

[data-theme="dark"] {
  --bg:          #11171A;
  --bg-panel:    #182025;
  --bg-recessed: #0A0E10;
  --dot-off:     #1E2A26;
  --text:        #ECEEE7;
  --text-dim:    #8B978E;
  --accent:      #D98C3D;
  --accent-soft: rgba(217, 140, 61, 0.16);
  --danger:      #C4513D;
  --danger-soft: rgba(196, 81, 61, 0.16);
  --success:     #6FAE7A;
  --border:      #283330;
  --shadow:      0 1px 0 rgba(255,255,255,0.03) inset;
}

[data-theme="light"] {
  --bg:          #E9EBE2;
  --bg-panel:    #F7F8F2;
  --bg-recessed: #D7DACB;
  --dot-off:     #C3C7B4;
  --text:        #1B2420;
  --text-dim:    #5C6F66;
  --accent:      #B8721E;
  --accent-soft: rgba(184, 114, 30, 0.14);
  --danger:      #A8412B;
  --danger-soft: rgba(168, 65, 43, 0.14);
  --success:     #3F7A4D;
  --border:      #D2D5C8;
  --shadow:      none;
}

body {
  background: var(--bg);
  color: var(--text);
  font-family: var(--font-body);
  -webkit-tap-highlight-color: transparent;
}

@media (prefers-reduced-motion: reduce) {
  * { animation-duration: 0.001ms !important; transition-duration: 0.001ms !important; }
}

.app {
  max-width: 480px;
  margin: 0 auto;
  min-height: 100vh;
  display: flex;
  flex-direction: column;
  padding-bottom: 84px;
}

.topbar {
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 16px 18px 10px;
}

.eyebrow {
  font-family: var(--font-display);
  text-transform: uppercase;
  letter-spacing: 0.12em;
  font-size: 0.7rem;
  font-weight: 600;
  color: var(--text-dim);
  display: block;
  margin-bottom: 8px;
}

.brand { margin-bottom: 0; color: var(--text); }
.brand-dim { color: var(--text-dim); }

.icon-btn {
  width: 36px;
  height: 36px;
  border-radius: 50%;
  border: 1px solid var(--border);
  background: var(--bg-panel);
  color: var(--text);
  font-size: 1rem;
  display: flex;
  align-items: center;
  justify-content: center;
  cursor: pointer;
}
.icon-btn:active { transform: scale(0.94); }

main {
  flex: 1;
  padding: 4px 16px 16px;
  display: flex;
  flex-direction: column;
  gap: var(--gap);
}

.view { display: none; flex-direction: column; gap: var(--gap); }
.view.is-active { display: flex; }

.panel {
  background: var(--bg-panel);
  border: 1px solid var(--border);
  border-radius: var(--radius);
  padding: 16px 18px;
  box-shadow: var(--shadow);
}

.hero-panel {
  background: var(--bg-recessed);
  border-color: var(--border);
  border-top: 2px solid var(--accent);
  padding: 20px 14px 16px;
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 10px;
}

#clockCanvas {
  width: 100%;
  max-width: 360px;
  height: auto;
  display: block;
}

.hero-meta {
  font-family: var(--font-display);
  font-size: 0.85rem;
  color: var(--text-dim);
  display: flex;
  align-items: center;
  gap: 8px;
  letter-spacing: 0.04em;
}
.ampm { color: var(--accent); font-weight: 700; }
.meta-divider { opacity: 0.5; }

.grid-2 {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: var(--gap);
}

.stat-panel { text-align: left; }
.stat-row { display: flex; align-items: baseline; gap: 4px; }
.stat-value {
  font-family: var(--font-display);
  font-size: 2.1rem;
  font-weight: 700;
  line-height: 1;
}
.stat-unit {
  font-family: var(--font-display);
  font-size: 1rem;
  color: var(--text-dim);
}

.week-display {
  font-family: var(--font-display);
  font-size: 1.6rem;
  font-weight: 700;
  letter-spacing: 0.03em;
  margin-bottom: 12px;
}

.week-panel.is-break .week-display { color: var(--danger); }

.week-track { display: flex; gap: 4px; flex-wrap: wrap; }
.tick {
  flex: 1 1 auto;
  min-width: 6px;
  height: 8px;
  border-radius: 2px;
  background: var(--dot-off);
}
.tick.is-filled { background: var(--accent); }
.week-panel.is-break .tick { background: var(--danger-soft); }
.week-panel.is-break .tick.is-filled { background: var(--danger); }

.week-empty p {
  margin: 0;
  color: var(--text-dim);
  font-size: 0.92rem;
}

.status-row {
  display: flex;
  align-items: center;
  gap: 8px;
  padding: 4px 6px;
  font-size: 0.85rem;
  color: var(--text-dim);
}
.status-dot {
  width: 8px;
  height: 8px;
  border-radius: 50%;
  background: var(--text-dim);
  flex-shrink: 0;
}
.status-dot.is-online { background: var(--success); box-shadow: 0 0 0 3px var(--accent-soft); }
.status-dot.is-offline { background: var(--danger); }
.status-dot.is-connecting { background: var(--accent); animation: pulse 1.4s ease-in-out infinite; }

@keyframes pulse {
  0%, 100% { opacity: 1; }
  50% { opacity: 0.35; }
}

.hint {
  font-size: 0.88rem;
  color: var(--text-dim);
  margin: 0 0 14px;
  line-height: 1.45;
}
.hint-small {
  display: block;
  margin-top: 10px;
  font-size: 0.78rem;
}

.field {
  display: flex;
  flex-direction: column;
  gap: 6px;
  margin-bottom: 14px;
}
.field-label {
  font-size: 0.8rem;
  color: var(--text-dim);
  text-transform: uppercase;
  letter-spacing: 0.06em;
  font-family: var(--font-display);
}
.field input[type="date"],
.field input[type="text"],
.field input[type="number"],
.field textarea {
  font-family: var(--font-body);
  font-size: 1rem;
  padding: 10px 12px;
  border-radius: var(--radius);
  border: 1px solid var(--border);
  background: var(--bg-recessed);
  color: var(--text);
  width: 100%;
  outline: none;
}
.field input:focus, .field textarea:focus { border-color: var(--accent); }
.announce-textarea {
  resize: none;
  font-size: 1.05rem;
  line-height: 1.5;
  min-height: 80px;
}
.announce-dur {
  font-size: 1.1rem;
  font-family: var(--font-display);
  font-weight: 700;
  letter-spacing: 0.04em;
}

.btn {
  width: 100%;
  border: none;
  border-radius: var(--radius);
  padding: 12px 16px;
  font-family: var(--font-body);
  font-size: 0.95rem;
  font-weight: 600;
  cursor: pointer;
}
.btn-primary {
  background: var(--accent);
  color: var(--bg-recessed);
}
.btn-primary:active { transform: scale(0.98); }
.btn-primary:disabled { opacity: 0.55; cursor: default; }
.btn-announce {
  padding: 15px 16px;
  font-size: 1.05rem;
  letter-spacing: 0.03em;
}

.btn-ghost {
  width: auto;
  background: transparent;
  color: var(--accent);
  border: 1px solid var(--accent);
  padding: 8px 14px;
  font-size: 0.85rem;
}
.btn-wide { width: 100%; text-align: center; }

.switch-row {
  display: flex;
  align-items: center;
  justify-content: space-between;
  cursor: pointer;
  font-size: 0.95rem;
}
.switch-row input[type="checkbox"] { display: none; }
.switch-track {
  width: 42px;
  height: 24px;
  border-radius: 12px;
  background: var(--dot-off);
  position: relative;
  transition: background 0.15s ease;
}
.switch-thumb {
  position: absolute;
  top: 2px;
  left: 2px;
  width: 20px;
  height: 20px;
  border-radius: 50%;
  background: var(--bg-panel);
  transition: transform 0.15s ease;
}
.switch-row input:checked + .switch-track { background: var(--accent); }
.switch-row input:checked + .switch-track .switch-thumb { transform: translateX(18px); }

/* ── Sliding pill toggle (11 vs 14 weeks) ─────────────────────────────── */
.pill-toggle-input { display: none; }
.pill-toggle-track {
  position: relative;
  display: flex;
  background: var(--bg-recessed);
  border: 1px solid var(--border);
  border-radius: 999px;
  padding: 4px;
  cursor: pointer;
  user-select: none;
}
.pill-toggle-thumb {
  position: absolute;
  top: 4px;
  left: 4px;
  width: calc(50% - 4px);
  height: calc(100% - 8px);
  background: var(--accent);
  border-radius: 999px;
  transition: transform 0.22s cubic-bezier(.4,0,.2,1);
  z-index: 0;
}
.pill-toggle-input:checked ~ .pill-toggle-track .pill-toggle-thumb {
  transform: translateX(100%);
}
.pill-toggle-opt {
  position: relative;
  z-index: 1;
  flex: 1;
  text-align: center;
  padding: 10px 4px;
  font-size: 0.85rem;
  font-weight: 700;
  color: var(--text-dim);
  line-height: 1.3;
  transition: color 0.22s ease;
}
.pill-toggle-opt small {
  font-weight: 500;
  font-size: 0.68rem;
  letter-spacing: 0.04em;
  text-transform: uppercase;
  opacity: 0.8;
}
.pill-toggle-opt-left { color: var(--bg-recessed); }
.pill-toggle-input:checked ~ .pill-toggle-track .pill-toggle-opt-left { color: var(--text-dim); }
.pill-toggle-input:checked ~ .pill-toggle-track .pill-toggle-opt-right { color: var(--bg-recessed); }

/* ── Matrix preview (mini LED-matrix mockup) ──────────────────────────── */
.matrix-preview-panel { display: flex; flex-direction: column; align-items: center; }
.matrix-frame {
  width: 100%;
  max-width: 320px;
  background: #000;
  border: 1px solid var(--border);
  border-radius: 4px;
  padding: 8px;
}
.matrix-frame canvas {
  width: 100%;
  height: auto;
  display: block;
  image-rendering: pixelated;
}

.tabbar {
  position: fixed;
  bottom: 0;
  left: 0;
  right: 0;
  max-width: 480px;
  margin: 0 auto;
  display: flex;
  background: var(--bg-panel);
  border-top: 1px solid var(--border);
  padding: 8px 4px calc(8px + env(safe-area-inset-bottom));
}
.tab {
  flex: 1;
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 2px;
  background: none;
  border: none;
  color: var(--text-dim);
  font-family: var(--font-body);
  font-size: 0.62rem;
  padding: 6px 0;
  cursor: pointer;
}
.tab-icon { font-size: 1.05rem; }
.tab.is-active { color: var(--accent); }

.toast {
  position: fixed;
  left: 50%;
  bottom: 92px;
  transform: translate(-50%, 12px);
  background: var(--bg-panel);
  color: var(--text);
  border: 1px solid var(--border);
  border-left: 3px solid var(--accent);
  border-radius: var(--radius);
  padding: 10px 16px;
  font-size: 0.88rem;
  max-width: 90%;
  opacity: 0;
  pointer-events: none;
  transition: opacity 0.2s ease, transform 0.2s ease;
  z-index: 50;
}
.toast.is-visible { opacity: 1; transform: translate(-50%, 0); }
.toast.is-error { border-left-color: var(--danger); }

.fan-panel { display: flex; flex-direction: column; }
.fan-row {
  display: flex;
  align-items: baseline;
  justify-content: space-between;
}
.fan-state {
  font-family: var(--font-display);
  font-size: 1.3rem;
  font-weight: 700;
}
.fan-state.is-on { color: var(--accent); }
.fan-mode {
  font-family: var(--font-display);
  font-size: 0.75rem;
  color: var(--text-dim);
  text-transform: uppercase;
  letter-spacing: 0.06em;
}

.fan-btn-row {
  display: flex;
  gap: 8px;
  margin-bottom: 4px;
}
.btn-toggle {
  flex: 1;
  width: auto;
  background: var(--bg-recessed);
  color: var(--text-dim);
  border: 1px solid var(--border);
  padding: 10px 0;
  font-size: 0.85rem;
}
.btn-toggle.is-active {
  background: var(--accent-soft);
  color: var(--accent);
  border-color: var(--accent);
}

/* ── Alarm volume ─────────────────────────────────────────────────────── */
.volume-row { display: flex; align-items: center; gap: 12px; margin-top: 8px; }
.volume-row input[type="range"] { flex: 1; accent-color: var(--accent); }
.volume-value {
  font-family: var(--font-display);
  min-width: 28px;
  text-align: right;
  color: var(--text-dim);
}

/* ── Alarm tab ─────────────────────────────────────────────────────────── */
.field-row { display: flex; gap: 10px; }
.field-row .field { flex: 1; }

.alarm-day-row { display: flex; gap: 6px; flex-wrap: wrap; margin-top: 6px; }
.alarm-day-chip {
  width: 30px; height: 30px;
  border-radius: 999px;
  border: 1px solid var(--border);
  background: var(--bg-recessed);
  color: var(--text-dim);
  font-family: var(--font-display);
  font-size: 0.8rem;
  cursor: pointer;
}
.alarm-day-chip.is-active {
  background: var(--accent-soft);
  color: var(--accent);
  border-color: var(--accent);
}

.alarm-item {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 10px;
  padding: 10px 0;
  border-bottom: 1px solid var(--border);
}
.alarm-item:last-child { border-bottom: none; }
.alarm-item-time {
  font-family: var(--font-display);
  font-size: 1.1rem;
}
.alarm-item-days { color: var(--text-dim); font-size: 0.78rem; margin-top: 2px; }
.alarm-item-actions { display: flex; align-items: center; gap: 8px; }
.alarm-item.is-inactive .alarm-item-time,
.alarm-item.is-inactive .alarm-item-days { opacity: 0.45; }
.alarm-del-btn {
  border: 1px solid var(--border);
  background: var(--bg-recessed);
  color: var(--text-dim);
  border-radius: 8px;
  padding: 4px 10px;
  font-size: 0.78rem;
  cursor: pointer;
}

@media (max-width: 340px) {
  .stat-value { font-size: 1.7rem; }
  .week-display { font-size: 1.3rem; }
}
)rawliteral";

// ── script.js ────────────────────────────────────────────────────────────────
const char PAGE_JS[] PROGMEM = R"rawliteral(
(function () {
  "use strict";

  var $ = function (id) { return document.getElementById(id); };

  var toastEl = $("toast");
  var toastTimer = null;
  function toast(msg, isError) {
    if (!toastEl) return;
    toastEl.textContent = msg;
    toastEl.classList.toggle("is-error", !!isError);
    toastEl.classList.add("is-visible");
    clearTimeout(toastTimer);
    toastTimer = setTimeout(function () {
      toastEl.classList.remove("is-visible");
    }, 2600);
  }

  function pad2(n) { return (n < 10 ? "0" : "") + n; }

  function postJSON(url, bodyObj) {
    return fetch(url, {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify(bodyObj || {})
    }).then(function (r) {
      if (!r.ok) throw new Error("HTTP " + r.status);
      var ct = r.headers.get("content-type") || "";
      return ct.indexOf("application/json") !== -1 ? r.json() : r.text();
    });
  }

  // ── 1) BOTTOM TAB NAVIGATION ──────────────────────────────────────────
  var tabs = Array.prototype.slice.call(document.querySelectorAll(".tab"));
  var views = Array.prototype.slice.call(document.querySelectorAll(".view"));

  function activateView(name) {
    views.forEach(function (v) {
      v.classList.toggle("is-active", v.id === "view-" + name);
    });
    tabs.forEach(function (t) {
      var active = t.getAttribute("data-view") === name;
      t.classList.toggle("is-active", active);
      t.setAttribute("aria-selected", active ? "true" : "false");
    });
    if (name === "semester") drawSemesterPreview();
    if (name === "function") drawFunctionPreview();
    if (name === "alarm" && typeof loadAlarms === "function") loadAlarms();
  }

  tabs.forEach(function (t) {
    t.addEventListener("click", function () {
      activateView(t.getAttribute("data-view"));
    });
  });

  // ── THEME TOGGLE ───────────────────────────────────────────────────────
  var themeToggle = $("themeToggle");
  var themeIcon = $("themeIcon");
  var darkModeSwitch = $("darkModeSwitch");

  function applyTheme(theme) {
    document.documentElement.setAttribute("data-theme", theme);
    localStorage.setItem("clockTheme", theme);
    if (themeIcon) themeIcon.innerHTML = theme === "dark" ? "&#9789;" : "&#9788;";
    if (darkModeSwitch) darkModeSwitch.checked = theme === "dark";
  }

  if (themeToggle) {
    themeToggle.addEventListener("click", function () {
      var cur = document.documentElement.getAttribute("data-theme") === "dark" ? "dark" : "light";
      applyTheme(cur === "dark" ? "light" : "dark");
    });
  }
  if (darkModeSwitch) {
    darkModeSwitch.addEventListener("change", function () {
      applyTheme(darkModeSwitch.checked ? "dark" : "light");
    });
  }
  applyTheme(document.documentElement.getAttribute("data-theme") === "light" ? "light" : "dark");

  // ── CLOCK CANVAS (dashboard hero) ───────────────────────────────────────
  var clockCanvas = $("clockCanvas");
  var clockCtx = clockCanvas ? clockCanvas.getContext("2d") : null;

  function drawClock(hh, mm) {
    if (!clockCtx) return;
    var w = clockCanvas.width, h = clockCanvas.height;
    clockCtx.clearRect(0, 0, w, h);
    var accent = getComputedStyle(document.documentElement).getPropertyValue("--accent").trim() || "#D98C3D";
    clockCtx.fillStyle = accent;
    clockCtx.font = "700 44px monospace";
    clockCtx.textAlign = "center";
    clockCtx.textBaseline = "middle";
    clockCtx.fillText(pad2(hh) + ":" + pad2(mm), w / 2, h / 2);
  }

  // ── TELEMETRY POLLING ────────────────────────────────────────────────
  var weekPanel = $("weekPanel");
  var weekConfigured = $("weekConfigured");
  var weekUnconfigured = $("weekUnconfigured");
  var weekDisplay = $("weekDisplay");
  var weekTrack = $("weekTrack");

  function renderWeekTrack(week, totalWeeks) {
    if (!weekTrack) return;
    weekTrack.innerHTML = "";
    for (var i = 1; i <= totalWeeks; i++) {
      var tick = document.createElement("span");
      tick.className = "tick" + (i <= week ? " is-filled" : "");
      weekTrack.appendChild(tick);
    }
  }

  var lastAcademic = { configured: false, isBreak: false, week: 0, totalWeeks: 11 };

  function applyTelemetry(t) {
    if (typeof t.unix_time === "number" && t.unix_time > 0) {
      var d = new Date(t.unix_time * 1000);
      var hh24 = d.getHours();
      var ampm = hh24 >= 12 ? "PM" : "AM";
      var hh12 = hh24 % 12; if (hh12 === 0) hh12 = 12;
      drawClock(hh12, d.getMinutes());
      window.__lastTelemetryTime = pad2(hh24) + ":" + pad2(d.getMinutes());
      var ampmLabel = $("ampmLabel");
      if (ampmLabel) ampmLabel.textContent = ampm;
      var dateLabel = $("dateLabel");
      if (dateLabel) {
        dateLabel.textContent = d.toLocaleDateString(undefined, {
          weekday: "short", month: "short", day: "numeric"
        });
      }
    }

    if (typeof t.temperature === "number") {
      var tv = $("tempValue");
      if (tv) tv.textContent = t.temperature.toFixed(1);
    }
    if (typeof t.humidity === "number") {
      var hv = $("humValue");
      if (hv) hv.textContent = t.humidity.toFixed(0);
    }

    var dot = $("statusDot");
    var statusText = $("statusText");
    if (dot && statusText) {
      dot.className = "status-dot is-online";
      statusText.textContent = "Connected";
    }

    var totalWeeks = t.term_weeks || 11;
    lastAcademic.totalWeeks = totalWeeks;
    if (weekPanel) {
      if (!t.term_configured) {
        lastAcademic.configured = false;
        weekPanel.classList.remove("is-break");
        if (weekConfigured) weekConfigured.hidden = true;
        if (weekUnconfigured) weekUnconfigured.hidden = false;
      } else if (t.is_break) {
        lastAcademic.configured = true;
        lastAcademic.isBreak = true;
        weekPanel.classList.add("is-break");
        if (weekConfigured) weekConfigured.hidden = false;
        if (weekUnconfigured) weekUnconfigured.hidden = true;
        if (weekDisplay) weekDisplay.textContent = "BREAK";
        renderWeekTrack(0, totalWeeks);
      } else {
        lastAcademic.configured = true;
        lastAcademic.isBreak = false;
        lastAcademic.week = t.week || 0;
        weekPanel.classList.remove("is-break");
        if (weekConfigured) weekConfigured.hidden = false;
        if (weekUnconfigured) weekUnconfigured.hidden = true;
        if (weekDisplay) weekDisplay.textContent = "WEEK " + (t.week || "--");
        renderWeekTrack(t.week || 0, totalWeeks);
      }
    }

    var fanStateLabel = $("fanStateLabel");
    var fanModeLabel = $("fanModeLabel");
    if (fanStateLabel) {
      fanStateLabel.textContent = t.fan_on ? "ON" : "OFF";
      fanStateLabel.classList.toggle("is-on", !!t.fan_on);
    }
    if (fanModeLabel) fanModeLabel.textContent = t.fan_manual ? "MANUAL" : "AUTO";
    highlightFanButtons(t.fan_manual, t.fan_forced);

    if (document.getElementById("view-semester").classList.contains("is-active")) {
      drawSemesterPreview();
    }
  }

  function pollTelemetry() {
    fetch("/telemetry")
      .then(function (r) { if (!r.ok) throw new Error("HTTP " + r.status); return r.json(); })
      .then(applyTelemetry)
      .catch(function () {
        var dot = $("statusDot");
        var statusText = $("statusText");
        if (dot && statusText) {
          dot.className = "status-dot is-offline";
          statusText.textContent = "Offline";
        }
      });
  }
  pollTelemetry();
  setInterval(pollTelemetry, 1000);

  // ── SEMESTER TAB — term length + term start save ────────────────────────
  var termWeeksSwitch = $("termWeeksSwitch"); // checked = 14 weeks
  var termStartInput = $("termStartInput");
  var saveTermBtn = $("saveTermBtn");
  var termSavedHint = $("termSavedHint");

  if (saveTermBtn) {
    saveTermBtn.addEventListener("click", function () {
      if (!termStartInput || !termStartInput.value) {
        toast("Pick a start date first", true);
        return;
      }
      var weeks = termWeeksSwitch && termWeeksSwitch.checked ? 14 : 11;
      var parts = termStartInput.value.split("-").map(Number);
      var localMidnight = new Date(parts[0], parts[1] - 1, parts[2], 0, 0, 0);
      var unix = Math.floor(localMidnight.getTime() / 1000);

      saveTermBtn.disabled = true;
      postJSON("/set_term", { term_start_unix: unix, weeks: weeks })
        .then(function () {
          if (termSavedHint) termSavedHint.textContent = "Saved " + new Date().toLocaleTimeString();
          toast("Term start saved");
          pollTelemetry();
        })
        .catch(function (e) { toast("Save failed: " + e.message, true); })
        .finally(function () { saveTermBtn.disabled = false; });
    });
  }

  // ── 2) MIDDLEMAN CLOUD HOLIDAY SYNC ───────────────────────────────────
  //   Holidays are independent of the term-start date — no "start of term"
  //   event needed, just a plain public holiday feed.
  //   Step 1 (calFetchBtn): while online, call a Google Apps Script Web
  //     App that reads the given public calendar and returns the FULL
  //     holiday list, shaped exactly like /api/calendar/import expects:
  //     {"replace":true,"events":[{"start":"YYYY-MM-DD","type":0,"title":"..."}]}
  //     — then cache that result in localStorage.
  //   Step 2 (calPushBtn): once connected to the clock's own Wi-Fi, read
  //     the cached list back out of localStorage and POST it to the
  //     ESP32's /api/calendar/import endpoint — no internet needed at
  //     that point.
  var GAS_ENDPOINT = "https://script.google.com/macros/s/AKfycbxP5ti-xUCSm1wREqWveijJHBPNKXh9zGKNhuZmJf9aCG6nP8BJ514aNLh2SxPt-40I/exec";
  var CACHE_KEY = "cachedHolidaySync";

  var calSyncUrl = $("calSyncUrl");
  var calFetchBtn = $("calFetchBtn");
  var calFetchStatus = $("calFetchStatus");
  var calPushBtn = $("calPushBtn");
  var calPushStatus = $("calPushStatus");

  (function restoreCalCache() {
    try {
      var raw = localStorage.getItem(CACHE_KEY);
      if (!raw) return;
      var cached = JSON.parse(raw);
      if (cached.calUrl && calSyncUrl) calSyncUrl.value = cached.calUrl;
      if (calFetchStatus && cached.events) {
        calFetchStatus.textContent = "Cached " + cached.events.length + " holidays - fetched " +
          new Date(cached.fetchedAt).toLocaleString();
      }
    } catch (e) { /* ignore malformed cache */ }
  })();

  if (calFetchBtn) {
    calFetchBtn.addEventListener("click", function () {
      var url = calSyncUrl ? calSyncUrl.value.trim() : "";
      if (!url) { toast("Enter a calendar URL first", true); return; }
      calFetchBtn.disabled = true;
      if (calFetchStatus) calFetchStatus.textContent = "Fetching...";

      var gasUrl = GAS_ENDPOINT + "?ical=" + encodeURIComponent(url);

      fetch(gasUrl)
        .then(function (r) {
          if (!r.ok) throw new Error("Middleman HTTP " + r.status);
          return r.json();
        })
        .then(function (data) {
          if (data && data.error) throw new Error(data.error);
          if (!data || !Array.isArray(data.events)) {
            throw new Error("No events[] in response");
          }
          var toCache = { calUrl: url, events: data.events, fetchedAt: Date.now() };
          localStorage.setItem(CACHE_KEY, JSON.stringify(toCache));

          if (calFetchStatus) {
            calFetchStatus.textContent = "Cached " + data.events.length + " holidays";
          }
          toast(data.events.length + " holidays cached - connect to clock Wi-Fi, then Push");
        })
        .catch(function (e) {
          if (calFetchStatus) calFetchStatus.textContent = "Fetch failed: " + e.message;
          toast("Cloud fetch failed", true);
        })
        .finally(function () { calFetchBtn.disabled = false; });
    });
  }

  if (calPushBtn) {
    calPushBtn.addEventListener("click", function () {
      var raw = localStorage.getItem(CACHE_KEY);
      if (!raw) { toast("Nothing cached yet - run step 1 first", true); return; }
      var cached;
      try {
        cached = JSON.parse(raw);
      } catch (e) {
        toast("Cached data is corrupt", true);
        return;
      }
      if (!Array.isArray(cached.events)) {
        toast("Cached data is incomplete", true);
        return;
      }

      calPushBtn.disabled = true;
      if (calPushStatus) calPushStatus.textContent = "Pushing to clock...";

      postJSON("/api/calendar/import", { replace: true, events: cached.events })
        .then(function (res) {
          if (calPushStatus) {
            var extra = res && res.truncated ? " (list truncated - device limit reached)" : "";
            calPushStatus.textContent = "Pushed " + (res ? res.imported : cached.events.length) +
              " holidays to clock at " + new Date().toLocaleTimeString() + extra;
          }
          toast("Clock updated with holiday calendar");
        })
        .catch(function (e) {
          if (calPushStatus) calPushStatus.textContent = "Push failed: " + e.message;
          toast("Push to clock failed - are you on its Wi-Fi?", true);
        })
        .finally(function () { calPushBtn.disabled = false; });
    });
  }

  // ── ANNOUNCEMENT (Function tab) ─────────────────────────────────────
  var announceInput = $("announceInput");
  var announceDuration = $("announceDuration");
  var sendAnnounceBtn = $("sendAnnounceBtn");
  var announceHint = $("announceHint");

  if (sendAnnounceBtn) {
    sendAnnounceBtn.addEventListener("click", function () {
      var msg = announceInput ? announceInput.value.trim() : "";
      var dur = announceDuration ? parseInt(announceDuration.value, 10) : 30;
      if (!msg) { toast("Type a message first", true); return; }
      if (!dur || dur < 5) dur = 5;
      if (dur > 120) dur = 120;

      sendAnnounceBtn.disabled = true;
      postJSON("/announce", { message: msg, duration_seconds: dur })
        .then(function () {
          if (announceHint) announceHint.textContent = "Sent for " + dur + "s";
          toast("Announcement sent to matrix");
          funcPreviewText = msg.toUpperCase();
        })
        .catch(function (e) { toast("Send failed: " + e.message, true); })
        .finally(function () { sendAnnounceBtn.disabled = false; });
    });
  }

  // ── ALARM TAB (DFPlayer ring schedules) ───────────────────────────────
  var DAY_LABELS = ["Sun","Mon","Tue","Wed","Thu","Fri","Sat"];
  var alarmList = $("alarmList");
  var alarmListEmpty = $("alarmListEmpty");
  var alarmHourInput = $("alarmHour");
  var alarmMinuteInput = $("alarmMinute");
  var alarmDurationInput = $("alarmDuration");
  var addAlarmBtn = $("addAlarmBtn");
  var alarmSaveHint = $("alarmSaveHint");
  var testAlarmBtn = $("testAlarmBtn");
  var testDurationInput = $("testDuration");
  var stopAlarmBtn = $("stopAlarmBtn");
  var alarmVolumeSlider = $("alarmVolumeSlider");
  var alarmVolumeValue = $("alarmVolumeValue");
  var alarmDayChips = Array.prototype.slice.call(document.querySelectorAll(".alarm-day-chip"));
  var selectedDays = {}; // day index -> true

  alarmDayChips.forEach(function (chip) {
    chip.addEventListener("click", function () {
      var d = chip.getAttribute("data-day");
      selectedDays[d] = !selectedDays[d];
      chip.classList.toggle("is-active", !!selectedDays[d]);
    });
  });

  function daysMaskToLabel(mask) {
    if (!mask) return "Every day";
    var parts = [];
    for (var i = 0; i < 7; i++) if (mask & (1 << i)) parts.push(DAY_LABELS[i]);
    return parts.join(", ");
  }

  function fmtAlarmTime(h, m) {
    var ampm = h >= 12 ? "PM" : "AM";
    var h12 = h % 12; if (h12 === 0) h12 = 12;
    return h12 + ":" + pad2(m) + " " + ampm;
  }

  function renderAlarms(data) {
    if (data && typeof data.volume === "number" && alarmVolumeSlider && !alarmVolumeSlider.dataset.dirty) {
      alarmVolumeSlider.value = data.volume;
      if (alarmVolumeValue) alarmVolumeValue.textContent = data.volume;
    }
    if (!alarmList) return;
    var alarms = (data && data.alarms) || [];
    if (alarmListEmpty) alarmListEmpty.hidden = alarms.length > 0;
    alarmList.innerHTML = "";
    alarms.forEach(function (a) {
      var row = document.createElement("div");
      row.className = "alarm-item" + (a.active ? "" : " is-inactive");

      var left = document.createElement("div");
      var timeEl = document.createElement("div");
      timeEl.className = "alarm-item-time";
      timeEl.textContent = fmtAlarmTime(a.hour, a.minute);
      var daysEl = document.createElement("div");
      daysEl.className = "alarm-item-days";
      var durTxt = (a.duration_sec != null ? a.duration_sec : 10) + "s ring";
      daysEl.textContent = daysMaskToLabel(a.days) + " \u00b7 " + durTxt;
      left.appendChild(timeEl);
      left.appendChild(daysEl);

      var actions = document.createElement("div");
      actions.className = "alarm-item-actions";

      var toggleBtn = document.createElement("button");
      toggleBtn.className = "btn btn-toggle" + (a.active ? " is-active" : "");
      toggleBtn.textContent = a.active ? "ON" : "OFF";
      toggleBtn.addEventListener("click", function () {
        postJSON("/api/alarm/toggle", { i: a.i, active: !a.active })
          .then(loadAlarms)
          .catch(function (e) { toast("Update failed: " + e.message, true); });
      });

      var delBtn = document.createElement("button");
      delBtn.className = "alarm-del-btn";
      delBtn.textContent = "Delete";
      delBtn.addEventListener("click", function () {
        postJSON("/api/alarm/delete", { i: a.i })
          .then(loadAlarms)
          .catch(function (e) { toast("Delete failed: " + e.message, true); });
      });

      actions.appendChild(toggleBtn);
      actions.appendChild(delBtn);
      row.appendChild(left);
      row.appendChild(actions);
      alarmList.appendChild(row);
    });
  }

  function loadAlarms() {
    fetch("/api/alarm/list")
      .then(function (r) { if (!r.ok) throw new Error("HTTP " + r.status); return r.json(); })
      .then(renderAlarms)
      .catch(function () { /* device offline — leave last-known list showing */ });
  }

  if (addAlarmBtn) {
    addAlarmBtn.addEventListener("click", function () {
      var h = alarmHourInput ? parseInt(alarmHourInput.value, 10) : NaN;
      var m = alarmMinuteInput ? parseInt(alarmMinuteInput.value, 10) : NaN;
      var dur = alarmDurationInput ? parseInt(alarmDurationInput.value, 10) : 10;
      if (isNaN(h) || h < 0 || h > 23 || isNaN(m) || m < 0 || m > 59) {
        toast("Enter a valid hour/minute", true);
        return;
      }
      if (isNaN(dur) || dur < 1 || dur > 60) {
        toast("Ring duration must be 1-60 seconds", true);
        return;
      }
      var mask = 0;
      Object.keys(selectedDays).forEach(function (d) { if (selectedDays[d]) mask |= (1 << parseInt(d, 10)); });

      addAlarmBtn.disabled = true;
      postJSON("/api/alarm/add", { hour: h, minute: m, days: mask, duration_sec: dur })
        .then(function (res) {
          if (res && res.ok === false) { toast("Couldn't add alarm: " + (res.error || "unknown"), true); return; }
          if (alarmSaveHint) alarmSaveHint.textContent = "Added " + fmtAlarmTime(h, m) + " (" + dur + "s)";
          toast("Alarm added");
          loadAlarms();
        })
        .catch(function (e) { toast("Add failed: " + e.message, true); })
        .finally(function () { addAlarmBtn.disabled = false; });
    });
  }

  if (testAlarmBtn) {
    testAlarmBtn.addEventListener("click", function () {
      var dur = testDurationInput ? parseInt(testDurationInput.value, 10) : 10;
      if (isNaN(dur) || dur < 1 || dur > 60) dur = 10;
      postJSON("/api/alarm/test", { duration_sec: dur })
        .then(function () { toast("Ringing for " + dur + "s\u2026"); })
        .catch(function (e) { toast("Test failed: " + e.message, true); });
    });
  }
  if (stopAlarmBtn) {
    stopAlarmBtn.addEventListener("click", function () {
      postJSON("/api/alarm/stop", {})
        .then(function () { toast("Stopped"); })
        .catch(function (e) { toast("Stop failed: " + e.message, true); });
    });
  }

  if (alarmVolumeSlider) {
    alarmVolumeSlider.addEventListener("input", function () {
      alarmVolumeSlider.dataset.dirty = "1";   // stop loadAlarms() from overwriting mid-drag
      if (alarmVolumeValue) alarmVolumeValue.textContent = alarmVolumeSlider.value;
    });
    alarmVolumeSlider.addEventListener("change", function () {
      var v = parseInt(alarmVolumeSlider.value, 10);
      postJSON("/api/alarm/volume", { volume: v })
        .then(function () { toast("Volume set to " + v); })
        .catch(function (e) { toast("Volume update failed: " + e.message, true); })
        .finally(function () { delete alarmVolumeSlider.dataset.dirty; });
    });
  }

  loadAlarms();

  // ── SETTINGS — sync time + fan control ──────────────────────────────
  var syncTimeBtn = $("syncTimeBtn");
  var lastSyncHint = $("lastSyncHint");
  if (syncTimeBtn) {
    syncTimeBtn.addEventListener("click", function () {
      syncTimeBtn.disabled = true;
      var unix = Math.floor(Date.now() / 1000);
      postJSON("/sync_time", { unix_time: unix })
        .then(function () {
          if (lastSyncHint) lastSyncHint.textContent = "Synced " + new Date().toLocaleTimeString();
          toast("Clock time synced");
        })
        .catch(function (e) { toast("Sync failed: " + e.message, true); })
        .finally(function () { syncTimeBtn.disabled = false; });
    });
  }

  var fanAutoBtn = $("fanAutoBtn");
  var fanOnBtn = $("fanOnBtn");
  var fanOffBtn = $("fanOffBtn");

  function highlightFanButtons(manual, forcedOn) {
    if (fanAutoBtn) fanAutoBtn.classList.toggle("is-active", !manual);
    if (fanOnBtn) fanOnBtn.classList.toggle("is-active", !!manual && !!forcedOn);
    if (fanOffBtn) fanOffBtn.classList.toggle("is-active", !!manual && !forcedOn);
  }

  function setFanMode(mode) {
    postJSON("/set_fan", { mode: mode })
      .then(function () { toast("Fan set to " + mode); pollTelemetry(); })
      .catch(function (e) { toast("Fan command failed: " + e.message, true); });
  }
  if (fanAutoBtn) fanAutoBtn.addEventListener("click", function () { setFanMode("auto"); });
  if (fanOnBtn) fanOnBtn.addEventListener("click", function () { setFanMode("on"); });
  if (fanOffBtn) fanOffBtn.addEventListener("click", function () { setFanMode("off"); });

  // ── 3) SIMULATED LED-MATRIX PREVIEWS ───────────────────────────────
  //   Renders a low-res 64x32 "panel" buffer (matching the real HUB75
  //   panel dimensions) then upscales it into the visible canvas with
  //   nearest-neighbor scaling, so the preview reads like the physical
  //   matrix rather than smooth web text.
  var PANEL_W = 64, PANEL_H = 32;

  function renderPixelPanel(visibleCanvas, drawFn) {
    if (!visibleCanvas) return;
    var buf = document.createElement("canvas");
    buf.width = PANEL_W;
    buf.height = PANEL_H;
    var bctx = buf.getContext("2d");
    bctx.fillStyle = "#000000";
    bctx.fillRect(0, 0, PANEL_W, PANEL_H);
    drawFn(bctx);

    var vctx = visibleCanvas.getContext("2d");
    vctx.imageSmoothingEnabled = false;
    vctx.clearRect(0, 0, visibleCanvas.width, visibleCanvas.height);
    vctx.drawImage(buf, 0, 0, PANEL_W, PANEL_H, 0, 0, visibleCanvas.width, visibleCanvas.height);
  }

  function drawSemesterPreview() {
    var canvas = $("semPreviewCanvas");
    if (!canvas) return;

    var timeStr = window.__lastTelemetryTime || "--:--";
    var weekStr;
    if (!lastAcademic.configured) weekStr = "NO TERM";
    else if (lastAcademic.isBreak) weekStr = "BREAK";
    else weekStr = "WK " + lastAcademic.week;

    renderPixelPanel(canvas, function (ctx) {
      ctx.textBaseline = "top";
      ctx.textAlign = "left";
      ctx.fillStyle = "#D98C3D";
      ctx.font = "bold 10px monospace";
      ctx.fillText(timeStr, 4, 3);

      ctx.fillStyle = "#6FAE7A";
      ctx.font = "bold 9px monospace";
      ctx.fillText(weekStr, 4, 17);

      var total = lastAcademic.totalWeeks || 11;
      var frac = lastAcademic.configured && !lastAcademic.isBreak
        ? Math.min(1, lastAcademic.week / total) : 0;
      ctx.fillStyle = "#222222";
      ctx.fillRect(4, 28, PANEL_W - 8, 2);
      ctx.fillStyle = "#D98C3D";
      ctx.fillRect(4, 28, (PANEL_W - 8) * frac, 2);
    });
  }

  var funcPreviewText = "NO CLASSES TODAY";
  var funcScrollX = PANEL_W;

  function drawFunctionPreview() {
    var canvas = $("funcPreviewCanvas");
    if (!canvas) return;
    renderPixelPanel(canvas, function (ctx) {
      ctx.textBaseline = "middle";
      ctx.textAlign = "left";
      ctx.font = "bold 11px monospace";
      ctx.fillStyle = "#D98C3D";
      ctx.fillText(funcPreviewText, funcScrollX, PANEL_H / 2);
    });
  }

  (function animateFunctionPreview() {
    var section = document.getElementById("view-function");
    if (section && section.classList.contains("is-active")) {
      var textWidthEstimate = funcPreviewText.length * 7;
      funcScrollX -= 1;
      if (funcScrollX < -textWidthEstimate) funcScrollX = PANEL_W;
      drawFunctionPreview();
    }
    requestAnimationFrame(animateFunctionPreview);
  })();

  drawSemesterPreview();
  drawFunctionPreview();

})();
)rawliteral";
