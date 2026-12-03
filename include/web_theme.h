#pragma once

// Shared ScanBox web theme for the device access point pages.
// Palette, controls and theme toggle mirror scanbox-front/index.html.

const char SCANBOX_THEME_META_AND_INIT[] = R"rawliteral(
  <meta name="theme-color" content="#f5f7fb">
  <script>
    (() => {
      const key = 'scanbox.theme';
      const media = window.matchMedia('(prefers-color-scheme: dark)');
      let saved = null;
      try { saved = localStorage.getItem(key); } catch {}
      const theme = saved === 'light' || saved === 'dark' ? saved : (media.matches ? 'dark' : 'light');
      document.documentElement.dataset.theme = theme;
      const meta = document.querySelector('meta[name="theme-color"]');
      if (meta) meta.content = theme === 'dark' ? '#0f1420' : '#f5f7fb';
    })();
  </script>
)rawliteral";

const char SCANBOX_THEME_STYLE[] = R"rawliteral(
  <style>
    :root{color-scheme:light;--ink:#172033;--muted:#68758b;--blue:#2864e8;--blue-strong:#2864e8;--blue-hover:#1d53ca;--line:#e3e8f1;--surface:#fff;--bg:#f5f7fb;--surface-soft:#fafbfe;--surface-muted:#f1f4f9;--surface-muted-2:#edf1f8;--surface-muted-hover:#e6ecf5;--surface-muted-2-hover:#e1e8f4;--field-border:#cfd7e5;--ink-soft:#26334a;--ink-muted:#44536b;--ink-faint:#526078;--weekend-icon:#8a94a6;--blue-tint:#eef3ff;--blue-tint-2:#edf3ff;--blue-tint-hover:#e0eaff;--blue-soft:#f7f9ff;--blue-soft-border:#d7e2f7;--blue-panel:#f7f9fd;--blue-panel-border:#dce5f4;--binding-border:#c7d7fb;--success-bg:#f0fbf4;--success-border:#b7e4c7;--success-ink:#176b40;--success-strong:#167647;--success-icon-bg:#d7f3e1;--success-row-border:#c5e8d0;--success-row-icon:#d9f3e2;--warning-bg:#fff9eb;--warning-border:#f0d7a5;--warning-ink:#895c12;--warning-row-bg:#fff0cf;--warning-row-ink:#704d13;--danger:#b42318;--danger-bg:#fff0ef;--danger-bg-hover:#ffe2df;--danger-strong:#c4322b;--danger-strong-hover:#a92722;--offline-dot:#c97878;--offline-ring:#c978781a;--online-dot:#5b9b71;--online-ring:#5b9b711a;--spinner-track:#ffffff75;--spinner-head:#fff;--on-accent:#fff;--field-bg:#fff;--shadow-card:#2635520b;--shadow-dialog:#17203333;--shadow-primary:#2864e82b;--focus-ring:#2864e81c;--backdrop:#17203366;--tab-active-shadow:#17203312;--tab-active-bg:#fff;--readonly-bg:#f5f7fb;--dialog-code-bg:#f1f4f9}
    :root[data-theme="dark"]{color-scheme:dark;--ink:#e8edf7;--muted:#9aa7bd;--blue:#7aa6ff;--blue-strong:#3568e8;--blue-hover:#2a56c7;--line:#2a3446;--surface:#161d2b;--bg:#0f1420;--surface-soft:#1b2333;--surface-muted:#1f2838;--surface-muted-2:#232d3f;--surface-muted-hover:#283347;--surface-muted-2-hover:#2a3549;--field-border:#37445c;--ink-soft:#d3dcea;--ink-muted:#b6c2d6;--ink-faint:#a8b4c8;--weekend-icon:#7d8aa0;--blue-tint:#1d2a45;--blue-tint-2:#1e2b47;--blue-tint-hover:#24355a;--blue-soft:#1a2437;--blue-soft-border:#2c3f63;--blue-panel:#1a2437;--blue-panel-border:#2a3a58;--binding-border:#35507f;--success-bg:#142a22;--success-border:#2d5a43;--success-ink:#8fe0b0;--success-strong:#7ed9a3;--success-icon-bg:#1d3b2c;--success-row-border:#2f5c45;--success-row-icon:#1d3b2c;--warning-bg:#2b2313;--warning-border:#5a4a22;--warning-ink:#e6c477;--warning-row-bg:#3a2e16;--warning-row-ink:#f0d391;--danger:#ff8b80;--danger-bg:#3a1c1c;--danger-bg-hover:#4a2323;--danger-strong:#c73f37;--danger-strong-hover:#a93229;--offline-dot:#c97878;--offline-ring:#c978781a;--online-dot:#6fbf8b;--online-ring:#6fbf8b1a;--spinner-track:#ffffff55;--spinner-head:#fff;--on-accent:#fff;--field-bg:#141b28;--shadow-card:#00000040;--shadow-dialog:#00000080;--shadow-primary:#3568e84d;--focus-ring:#7aa6ff33;--backdrop:#000000a6;--tab-active-shadow:#00000040;--tab-active-bg:#232d3f;--readonly-bg:#1b2333;--dialog-code-bg:#232d3f}
    *{box-sizing:border-box}
    body{margin:0;min-height:100vh;background:var(--bg);color:var(--ink);font:16px/1.5 system-ui,-apple-system,"Segoe UI",sans-serif;caret-color:transparent}
    input:not([readonly]),textarea:not([readonly]),[contenteditable="true"]{caret-color:auto}
    button,input{font:inherit}button{cursor:pointer}
    .shell{width:min(100% - 32px,480px);margin:0 auto}
    header{height:76px;display:flex;align-items:center;justify-content:space-between;border-bottom:1px solid var(--line)}
    .brand{display:flex;align-items:center;gap:10px;color:inherit;text-decoration:none;border-radius:8px}
    .brand:hover{opacity:.85}
    .brand:focus-visible{outline:2px solid var(--blue);outline-offset:4px}
    .brand-text{font-size:22px;font-weight:750;letter-spacing:-.035em}
    .header-actions{display:flex;align-items:center;gap:8px}
    main{padding:24px 0 48px}
    .card{background:var(--surface);border:1px solid var(--line);border-radius:24px;padding:26px;box-shadow:0 18px 50px var(--shadow-card)}
    h1{margin:0;font-size:clamp(28px,6vw,36px);line-height:1.12;letter-spacing:-.045em}
    p{margin:12px 0 0}
    a{color:var(--blue)}
    strong{font-weight:700}
    code{font:600 13px ui-monospace,SFMono-Regular,Consolas,monospace;color:var(--ink);background:var(--dialog-code-bg);padding:2px 6px;border-radius:6px;overflow-wrap:anywhere}
    .code-block{display:block;margin-top:8px;padding:12px 14px;border:1px solid var(--line);border-radius:12px;background:var(--surface-soft);font-weight:500;word-break:break-all}
    .hint{margin-top:24px;color:var(--muted);font-size:13px}
    .button{display:inline-flex;align-items:center;justify-content:center;gap:8px;border:0;border-radius:12px;padding:12px 18px;font-weight:650;text-decoration:none;transition:transform .15s,background .15s}
    .button:active{transform:scale(.98)}
    .button:focus-visible{outline:2px solid var(--blue);outline-offset:2px}
    .button-primary{background:var(--blue-strong);color:var(--on-accent);box-shadow:0 8px 20px var(--shadow-primary)}
    .button-primary:hover{background:var(--blue-hover)}
    .button:disabled{cursor:wait;opacity:.72}
    .button:disabled:active{transform:none}
    .button-secondary{background:var(--surface-muted-2);color:var(--ink-soft)}
    .button.icon-action{width:44px;height:44px;padding:0;display:inline-grid;place-items:center;border-radius:12px;flex:none}
    .button.icon-action svg{width:20px;height:20px;fill:none;stroke:currentColor;stroke-width:1.8;stroke-linecap:round;stroke-linejoin:round;flex:none}
    .theme-toggle .theme-icon-sun{display:none}
    :root[data-theme="dark"] .theme-toggle .theme-icon-moon{display:none}
    :root[data-theme="dark"] .theme-toggle .theme-icon-sun{display:block}
    .field{width:100%;padding:14px 15px;border:1px solid var(--field-border);border-radius:12px;background:var(--field-bg);color:var(--ink);outline:none;font:600 16px ui-monospace,SFMono-Regular,Consolas,monospace;letter-spacing:.025em}
    .field:focus{border-color:var(--blue);box-shadow:0 0 0 3px var(--focus-ring)}
    .field::placeholder{color:var(--muted);opacity:.75;font-weight:500;letter-spacing:0}
    .password-field{position:relative}
    .password-field .field{padding-right:52px}
    .password-toggle{position:absolute;right:8px;top:50%;transform:translateY(-50%);width:38px;height:38px;padding:0;border:0;border-radius:9px;background:transparent;color:var(--muted);display:grid;place-items:center;transition:background .15s,color .15s}
    .password-toggle:hover{background:var(--surface-muted-2);color:var(--ink-muted)}
    .password-toggle:focus-visible{outline:2px solid var(--blue);outline-offset:2px}
    .password-toggle svg{width:19px;height:19px;fill:none;stroke:currentColor;stroke-width:1.8;stroke-linecap:round;stroke-linejoin:round}
    .password-toggle .slash{display:none}
    .password-toggle[aria-pressed="true"] .slash{display:block}
    @media(max-width:520px){header{height:68px}main{padding-top:16px}.card{padding:20px;border-radius:20px}}
  </style>
)rawliteral";

const char SCANBOX_THEME_TOGGLE[] = R"rawliteral(
  <button id="themeToggle" class="button button-secondary icon-action theme-toggle" type="button" aria-label="Включить тёмную тему" title="Тёмная тема">
    <svg class="theme-icon theme-icon-moon" viewBox="0 0 24 24" aria-hidden="true"><path d="M21 12.8A9 9 0 1 1 11.2 3a7 7 0 0 0 9.8 9.8Z"></path></svg>
    <svg class="theme-icon theme-icon-sun" viewBox="0 0 24 24" aria-hidden="true"><circle cx="12" cy="12" r="4"></circle><path d="M12 2v2M12 20v2M4.93 4.93l1.41 1.41M17.66 17.66l1.41 1.41M2 12h2M20 12h2M6.34 17.66l-1.41 1.41M19.07 4.93l-1.41 1.41"></path></svg>
  </button>
)rawliteral";

const char SCANBOX_THEME_SCRIPT[] = R"rawliteral(
  <script>
    (() => {
      const toggle = document.getElementById('themeToggle');
      if (!toggle) return;
      const key = 'scanbox.theme';
      const media = window.matchMedia('(prefers-color-scheme: dark)');
      const meta = document.querySelector('meta[name="theme-color"]');
      const currentTheme = () => document.documentElement.dataset.theme === 'dark' ? 'dark' : 'light';
      function updateLabels() {
        const nextTheme = currentTheme() === 'dark' ? 'light' : 'dark';
        toggle.setAttribute('aria-label', nextTheme === 'dark' ? 'Включить тёмную тему' : 'Включить светлую тему');
        toggle.title = nextTheme === 'dark' ? 'Тёмная тема' : 'Светлая тема';
      }
      function applyTheme(theme, persist) {
        document.documentElement.dataset.theme = theme;
        if (meta) meta.content = theme === 'dark' ? '#0f1420' : '#f5f7fb';
        updateLabels();
        if (persist) {
          try { localStorage.setItem(key, theme); } catch {}
        }
      }
      toggle.addEventListener('click', () => {
        applyTheme(currentTheme() === 'dark' ? 'light' : 'dark', true);
      });
      const handleSystemThemeChange = (event) => {
        let saved = null;
        try { saved = localStorage.getItem(key); } catch {}
        if (saved === 'light' || saved === 'dark') return;
        applyTheme(event.matches ? 'dark' : 'light', false);
      };
      if (media.addEventListener) media.addEventListener('change', handleSystemThemeChange);
      else if (media.addListener) media.addListener(handleSystemThemeChange);
      updateLabels();
    })();
  </script>
)rawliteral";
