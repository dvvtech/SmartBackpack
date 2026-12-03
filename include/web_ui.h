#pragma once

// Shared ScanBox web UI for the device access point pages.
// Palette, controls, theme toggle and localization mirror scanbox-front/index.html.

const char SCANBOX_UI_META_AND_INIT[] = R"rawliteral(
  <meta name="theme-color" content="#f5f7fb">
  <script>
    (() => {
      const THEME_KEY = 'scanbox.theme';
      const LOCALE_KEY = 'scanbox.locale';
      const TRANSLATIONS = {
        ru: {
          'brand.aria': 'ScanBox — на главную',
          'brand.title': 'На главную',
          'language.switch': 'Переключить на английский',
          'header.theme.toDark': 'Включить тёмную тему',
          'header.theme.toLight': 'Включить светлую тему',
          'header.theme.dark': 'Тёмная тема',
          'header.theme.light': 'Светлая тема',
          'provisioning.title': 'Настройка SmartBackpack',
          'provisioning.heading': 'Настройка Wi-Fi',
          'provisioning.intro': 'Выберите сеть из списка или введите имя вручную.',
          'provisioning.wifiNote': 'Поддерживаются только сети Wi-Fi 2,4 ГГц.',
          'scan.initial': 'Ищем сети…',
          'scan.button': 'Сканировать',
          'scan.scanningButton': 'Сканирование…',
          'scan.scanning': 'Сканируем сети… это может занять несколько секунд.',
          'scan.none': 'Сети не найдены. Попробуйте сканировать ещё раз.',
          'scan.error': 'Не удалось получить список сетей. Попробуйте ещё раз.',
          'scan.selected': 'Выбрана сеть: {ssid}',
          'scan.found': 'Найдено {count}. Выберите сеть из списка.',
          'scan.networkOne': '{count} сеть',
          'scan.networkFew': '{count} сети',
          'scan.networkMany': '{count} сетей',
          'scan.signal': 'Уровень сигнала: {rssi} дБм',
          'scan.locked': 'Защищена паролем',
          'form.ssid': 'Имя сети (SSID)',
          'form.ssidPlaceholder': 'Выберите сеть или введите имя',
          'form.password': 'Пароль',
          'form.showPassword': 'Показать пароль',
          'form.hidePassword': 'Скрыть пароль',
          'form.submit': 'Сохранить и подключиться',
          'form.submitting': 'Подключаемся...',
          'recovery.title': 'Восстановление ScanBox',
          'recovery.heading': 'Данные ScanBox',
          'recovery.mac': 'MAC-адрес:',
          'recovery.token': 'Код сопряжения:',
          'recovery.instructions': 'Переключите телефон с ScanBox-Setup на Wi-Fi сеть с доступом в интернет, затем откройте ссылку:',
          'recovery.open': 'Открыть ScanBox и восстановить профиль',
          'recovery.hint': 'Эта точка настройки автоматически отключится через 10 минут.',
          'success.title': 'Wi-Fi подключен',
          'success.heading': 'Wi-Fi подключен',
          'success.text': 'Устройство подключилось к сети. Теперь вручную переключите телефон с ScanBox-Setup на Wi-Fi сеть с доступом в интернет, затем вернитесь на эту страницу и нажмите ссылку:',
          'success.token': 'Код сопряжения:',
          'success.open': 'Открыть ScanBox',
          'success.manualHint': 'Если страница закроется, откройте ссылку вручную:',
          'error.title': 'Ошибка подключения',
          'error.heading': 'Не удалось подключиться к Wi-Fi',
          'error.text': 'Проверьте имя сети и пароль и попробуйте снова.',
          'error.back': 'Вернуться к настройке'
        },
        en: {
          'brand.aria': 'ScanBox — home',
          'brand.title': 'Home',
          'language.switch': 'Switch to Russian',
          'header.theme.toDark': 'Switch to dark theme',
          'header.theme.toLight': 'Switch to light theme',
          'header.theme.dark': 'Dark theme',
          'header.theme.light': 'Light theme',
          'provisioning.title': 'SmartBackpack setup',
          'provisioning.heading': 'Wi-Fi setup',
          'provisioning.intro': 'Choose a network from the list or enter its name manually.',
          'provisioning.wifiNote': 'Only 2.4 GHz Wi-Fi networks are supported.',
          'scan.initial': 'Looking for networks…',
          'scan.button': 'Scan',
          'scan.scanningButton': 'Scanning…',
          'scan.scanning': 'Scanning for networks… this may take a few seconds.',
          'scan.none': 'No networks found. Try scanning again.',
          'scan.error': 'Could not get the network list. Try again.',
          'scan.selected': 'Selected network: {ssid}',
          'scan.found': 'Found {count}. Choose a network from the list.',
          'scan.networkOne': '{count} network',
          'scan.networkFew': '{count} networks',
          'scan.networkMany': '{count} networks',
          'scan.signal': 'Signal level: {rssi} dBm',
          'scan.locked': 'Password protected',
          'form.ssid': 'Network name (SSID)',
          'form.ssidPlaceholder': 'Choose a network or enter a name',
          'form.password': 'Password',
          'form.showPassword': 'Show password',
          'form.hidePassword': 'Hide password',
          'form.submit': 'Save and connect',
          'form.submitting': 'Connecting…',
          'recovery.title': 'ScanBox recovery',
          'recovery.heading': 'ScanBox details',
          'recovery.mac': 'MAC address:',
          'recovery.token': 'Pairing code:',
          'recovery.instructions': 'Switch your phone from ScanBox-Setup to a Wi-Fi network with internet access, then open the link:',
          'recovery.open': 'Open ScanBox and restore the profile',
          'recovery.hint': 'This setup access point will turn off automatically in 10 minutes.',
          'success.title': 'Wi-Fi connected',
          'success.heading': 'Wi-Fi connected',
          'success.text': 'The device is connected to the network. Now manually switch your phone from ScanBox-Setup to a Wi-Fi network with internet access, then return to this page and open the link:',
          'success.token': 'Pairing code:',
          'success.open': 'Open ScanBox',
          'success.manualHint': 'If the page closes, open the link manually:',
          'error.title': 'Connection error',
          'error.heading': 'Could not connect to Wi-Fi',
          'error.text': 'Check the network name and password and try again.',
          'error.back': 'Back to setup'
        }
      };

      const media = window.matchMedia('(prefers-color-scheme: dark)');
      let savedTheme = null;
      try { savedTheme = localStorage.getItem(THEME_KEY); } catch {}
      const theme = savedTheme === 'light' || savedTheme === 'dark' ? savedTheme : (media.matches ? 'dark' : 'light');
      document.documentElement.dataset.theme = theme;
      const meta = document.querySelector('meta[name="theme-color"]');
      if (meta) meta.content = theme === 'dark' ? '#0f1420' : '#f5f7fb';

      let savedLocale = null;
      try { savedLocale = localStorage.getItem(LOCALE_KEY); } catch {}
      const locale = savedLocale === 'ru' || savedLocale === 'en'
        ? savedLocale
        : ((navigator.language || '').toLowerCase().startsWith('ru') ? 'ru' : 'en');
      document.documentElement.lang = locale;

      let currentLocale = locale;
      function t(key, values) {
        const text = TRANSLATIONS[currentLocale]?.[key] ?? TRANSLATIONS.ru[key] ?? key;
        if (!values) return text;
        return Object.entries(values).reduce(
          (result, [name, value]) => result.replaceAll('{' + name + '}', String(value)),
          text
        );
      }

      window.scanboxI18n = {
        t,
        getLocale: () => currentLocale,
        setLocale: (nextLocale) => {
          currentLocale = nextLocale === 'en' ? 'en' : 'ru';
          document.documentElement.lang = currentLocale;
        }
      };
    })();
  </script>
)rawliteral";

const char SCANBOX_UI_STYLE[] = R"rawliteral(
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
    .language-toggle{height:44px;min-width:56px;padding:0 10px;display:inline-flex;align-items:center;justify-content:center;gap:5px;border-radius:12px;flex:none}
    .language-toggle svg{width:18px;height:18px;fill:none;stroke:currentColor;stroke-width:1.8;stroke-linecap:round;stroke-linejoin:round;flex:none}
    .language-toggle .language-code{font-size:12px;font-weight:750;letter-spacing:.04em}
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
    @media(max-width:500px){.language-toggle{height:40px;min-width:48px;padding:0 8px;gap:4px;border-radius:10px}.language-toggle svg{width:16px;height:16px}.language-toggle .language-code{font-size:11px}}
  </style>
)rawliteral";

const char SCANBOX_UI_HEADER_ACTIONS[] = R"rawliteral(
  <button id="languageToggle" class="button button-secondary language-toggle" type="button" aria-label="Переключить на английский" title="Переключить на английский" data-i18n-aria-label="language.switch" data-i18n-title="language.switch">
    <svg viewBox="0 0 24 24" aria-hidden="true"><circle cx="12" cy="12" r="9"></circle><path d="M3 12h18"></path><path d="M12 3a15 15 0 0 1 0 18a15 15 0 0 1 0-18Z"></path></svg>
    <span id="languageCode" class="language-code">RU</span>
  </button>
  <button id="themeToggle" class="button button-secondary icon-action theme-toggle" type="button" aria-label="Включить тёмную тему" title="Тёмная тема">
    <svg class="theme-icon theme-icon-moon" viewBox="0 0 24 24" aria-hidden="true"><path d="M21 12.8A9 9 0 1 1 11.2 3a7 7 0 0 0 9.8 9.8Z"></path></svg>
    <svg class="theme-icon theme-icon-sun" viewBox="0 0 24 24" aria-hidden="true"><circle cx="12" cy="12" r="4"></circle><path d="M12 2v2M12 20v2M4.93 4.93l1.41 1.41M17.66 17.66l1.41 1.41M2 12h2M20 12h2M6.34 17.66l-1.41 1.41M19.07 4.93l-1.41 1.41"></path></svg>
  </button>
)rawliteral";

const char SCANBOX_UI_SCRIPT[] = R"rawliteral(
  <script>
    (() => {
      const i18n = window.scanboxI18n;
      if (!i18n) return;
      const t = i18n.t;
      const THEME_KEY = 'scanbox.theme';
      const LOCALE_KEY = 'scanbox.locale';
      const media = window.matchMedia('(prefers-color-scheme: dark)');
      const themeToggle = document.getElementById('themeToggle');
      const languageToggle = document.getElementById('languageToggle');
      const languageCode = document.getElementById('languageCode');
      const meta = document.querySelector('meta[name="theme-color"]');

      function applyStaticTranslations() {
        for (const element of document.querySelectorAll('[data-i18n]')) {
          element.textContent = t(element.dataset.i18n);
        }
        for (const element of document.querySelectorAll('[data-i18n-aria-label]')) {
          element.setAttribute('aria-label', t(element.dataset.i18nAriaLabel));
        }
        for (const element of document.querySelectorAll('[data-i18n-title]')) {
          element.title = t(element.dataset.i18nTitle);
        }
        for (const element of document.querySelectorAll('[data-i18n-placeholder]')) {
          element.setAttribute('placeholder', t(element.dataset.i18nPlaceholder));
        }
      }

      function currentTheme() {
        return document.documentElement.dataset.theme === 'dark' ? 'dark' : 'light';
      }

      function updateThemeLabels() {
        if (!themeToggle) return;
        const nextTheme = currentTheme() === 'dark' ? 'light' : 'dark';
        themeToggle.setAttribute('aria-label', nextTheme === 'dark' ? t('header.theme.toDark') : t('header.theme.toLight'));
        themeToggle.title = nextTheme === 'dark' ? t('header.theme.dark') : t('header.theme.light');
      }

      function applyTheme(theme, persist) {
        document.documentElement.dataset.theme = theme;
        if (meta) meta.content = theme === 'dark' ? '#0f1420' : '#f5f7fb';
        updateThemeLabels();
        if (persist) {
          try { localStorage.setItem(THEME_KEY, theme); } catch {}
        }
      }

      function updateLanguageUi() {
        if (languageCode) languageCode.textContent = i18n.getLocale().toUpperCase();
        if (languageToggle) {
          languageToggle.setAttribute('aria-label', t('language.switch'));
          languageToggle.title = t('language.switch');
        }
        updateThemeLabels();
      }

      function applyLocale(locale, persist) {
        i18n.setLocale(locale);
        if (persist) {
          try { localStorage.setItem(LOCALE_KEY, i18n.getLocale()); } catch {}
        }
        applyStaticTranslations();
        updateLanguageUi();
        document.dispatchEvent(new CustomEvent('scanbox:localechange', { detail: { locale: i18n.getLocale() } }));
      }

      if (themeToggle) {
        themeToggle.addEventListener('click', () => {
          applyTheme(currentTheme() === 'dark' ? 'light' : 'dark', true);
        });
      }

      if (languageToggle) {
        languageToggle.addEventListener('click', () => {
          applyLocale(i18n.getLocale() === 'ru' ? 'en' : 'ru', true);
        });
      }

      const handleSystemThemeChange = (event) => {
        let saved = null;
        try { saved = localStorage.getItem(THEME_KEY); } catch {}
        if (saved === 'light' || saved === 'dark') return;
        applyTheme(event.matches ? 'dark' : 'light', false);
      };
      if (media.addEventListener) media.addEventListener('change', handleSystemThemeChange);
      else if (media.addListener) media.addListener(handleSystemThemeChange);

      applyLocale(i18n.getLocale(), false);
    })();
  </script>
)rawliteral";
