#pragma once

#include "web_ui.h"

const char PROVISIONING_PAGE_STYLE[] = R"rawliteral(
  <style>
    .intro{margin:12px 0 0;color:var(--muted);font-size:16px}
    .wifi-note{display:block;margin-top:6px;color:var(--muted);font-size:12px}
    .scan-bar{display:flex;align-items:center;justify-content:space-between;gap:12px;margin-top:22px}
    .scan-status{color:var(--muted);font-size:14px}
    .scan-button{margin:0;padding:9px 14px;border:1px solid var(--blue);border-radius:12px;background:var(--surface);color:var(--blue);font:inherit;font-size:14px;font-weight:650;cursor:pointer;white-space:nowrap;transition:background .15s,transform .15s}
    .scan-button:hover{background:var(--blue-tint)}
    .scan-button:active{transform:scale(.98)}
    .scan-button:disabled{opacity:.6;cursor:wait}
    .scan-button:focus-visible{outline:2px solid var(--blue);outline-offset:2px}
    .network-list{margin-top:10px;border:1px solid var(--line);border-radius:14px;max-height:260px;overflow-y:auto;background:var(--field-bg);scrollbar-color:var(--field-border) transparent}
    .network-list[hidden]{display:none}
    .network-item{display:flex;align-items:center;gap:12px;width:100%;margin:0;padding:12px 14px;border:0;border-radius:0;border-bottom:1px solid var(--line);background:transparent;color:inherit;font:inherit;text-align:left;cursor:pointer}
    .network-item:last-child{border-bottom:0}
    .network-item:not(:disabled):hover{background:var(--surface-muted)}
    .network-item:focus-visible{outline:2px solid var(--blue);outline-offset:-2px}
    .network-item:disabled{opacity:.6;cursor:not-allowed}
    .network-item[aria-pressed="true"]{background:var(--blue-tint);box-shadow:inset 3px 0 var(--blue)}
    .network-name{flex:1;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
    .network-meta{display:flex;align-items:center;gap:6px;color:var(--muted);font-size:12px;white-space:nowrap}
    .bars{display:inline-flex;align-items:flex-end;gap:2px;height:14px}
    .bars i{display:block;width:3px;border-radius:1px;background:var(--field-border)}
    .bars i:nth-child(1){height:4px}.bars i:nth-child(2){height:8px}.bars i:nth-child(3){height:11px}.bars i:nth-child(4){height:14px}
    .bars i.on{background:var(--blue)}
    .field-label{display:block;margin:18px 0 8px;font-weight:600}
    #ssid,#password{font-family:inherit;letter-spacing:0;font-weight:500}
    .field[readonly]{opacity:.65;cursor:not-allowed}
    .password-toggle:disabled{opacity:.5;cursor:not-allowed}
    .submit-button{width:100%;margin-top:22px}
    .submit-button:disabled{opacity:.75;cursor:wait}
    .spinner{display:none;width:16px;height:16px;border:2px solid var(--spinner-track);border-top-color:var(--spinner-head);border-radius:50%;animation:spin .7s linear infinite}
    .submit-button[aria-busy="true"] .spinner{display:inline-block}
    @keyframes spin{to{transform:rotate(360deg)}}
  </style>
)rawliteral";

const char PROVISIONING_PAGE_BODY[] = R"rawliteral(
        <h1 data-i18n="provisioning.heading">Настройка Wi-Fi</h1>
        <p class="intro" data-i18n="provisioning.intro">Выберите сеть из списка или введите имя вручную.</p>
        <small class="wifi-note" data-i18n="provisioning.wifiNote">Поддерживаются только сети Wi-Fi 2,4 ГГц.</small>
        <div class="scan-bar">
          <span class="scan-status" id="scan-status" role="status" data-i18n="scan.initial">Ищем сети…</span>
          <button class="scan-button" id="scan-button" type="button" data-i18n="scan.button">Сканировать</button>
        </div>
        <div class="network-list" id="network-list" hidden></div>
        <form id="wifi-form" method="post" action="/save">
          <label class="field-label" for="ssid" data-i18n="form.ssid">Имя сети (SSID)</label>
          <input class="field" id="ssid" name="ssid" maxlength="32" required autocomplete="off" placeholder="Выберите сеть или введите имя" data-i18n-placeholder="form.ssidPlaceholder">
          <label class="field-label" for="password" data-i18n="form.password">Пароль</label>
          <div class="password-field">
            <input class="field" id="password" name="password" type="password" maxlength="63" autocomplete="new-password">
            <button class="password-toggle" type="button" aria-label="Показать пароль" title="Показать пароль" aria-pressed="false" data-i18n-aria-label="form.showPassword" data-i18n-title="form.showPassword">
              <svg viewBox="0 0 24 24" aria-hidden="true"><path d="M2 12s3.6-7 10-7 10 7 10 7-3.6 7-10 7S2 12 2 12z"></path><circle cx="12" cy="12" r="3"></circle><path class="slash" d="M3 3l18 18"></path></svg>
            </button>
          </div>
          <button id="submit-button" class="button button-primary submit-button" type="submit"><span class="spinner" aria-hidden="true"></span><span class="submit-label" data-i18n="form.submit">Сохранить и подключиться</span></button>
        </form>
  <script>
    const i18n = window.scanboxI18n;
    const t = (key, values) => i18n ? i18n.t(key, values) : key;
    const statusLabel = document.getElementById('scan-status');
    const scanButton = document.getElementById('scan-button');
    const networkList = document.getElementById('network-list');
    const ssidField = document.getElementById('ssid');
    const passwordField = document.getElementById('password');
    const passwordToggle = document.querySelector('.password-toggle');
    const form = document.getElementById('wifi-form');
    const submitButton = document.getElementById('submit-button');
    let lastNetworks = [];
    let scanState = 'idle';
    let scanning = false;
    let formBusy = false;

    function setStatus(text) {
      statusLabel.textContent = text;
    }

    function networkCountLabel(count) {
      let key = 'scan.networkMany';
      if (i18n && i18n.getLocale() === 'en') {
        key = count === 1 ? 'scan.networkOne' : 'scan.networkMany';
      } else {
        const mod100 = count % 100;
        const mod10 = count % 10;
        if (mod100 < 11 || mod100 > 14) {
          if (mod10 === 1) {
            key = 'scan.networkOne';
          } else if (mod10 >= 2 && mod10 <= 4) {
            key = 'scan.networkFew';
          }
        }
      }
      return t(key, { count: count });
    }

    function setScanning(value) {
      scanning = value;
      scanButton.disabled = value || formBusy;
      scanButton.textContent = t(value ? 'scan.scanningButton' : 'scan.button');
    }

    function updatePasswordToggleLabel() {
      const visible = passwordField.type === 'text';
      const key = visible ? 'form.hidePassword' : 'form.showPassword';
      passwordToggle.setAttribute('aria-label', t(key));
      passwordToggle.title = t(key);
    }

    function updateSubmitLabel() {
      const busy = submitButton.getAttribute('aria-busy') === 'true';
      submitButton.querySelector('.submit-label').textContent = t(busy ? 'form.submitting' : 'form.submit');
    }

    function setFormBusy(busy) {
      formBusy = busy;
      ssidField.readOnly = busy;
      passwordField.readOnly = busy;
      passwordToggle.disabled = busy;
      scanButton.disabled = busy || scanning;
      networkList.querySelectorAll('.network-item').forEach(function(item) {
        item.disabled = busy;
      });
      submitButton.disabled = busy;
      if (busy) {
        submitButton.setAttribute('aria-busy', 'true');
      } else {
        submitButton.removeAttribute('aria-busy');
      }
      updateSubmitLabel();
    }

    function makeSignalBars(rssi) {
      const level = rssi >= -55 ? 4 : rssi >= -67 ? 3 : rssi >= -78 ? 2 : 1;
      const bars = document.createElement('span');
      bars.className = 'bars';
      bars.title = t('scan.signal', { rssi: rssi });
      for (let i = 0; i < 4; i++) {
        const bar = document.createElement('i');
        if (i < level) {
          bar.className = 'on';
        }
        bars.appendChild(bar);
      }
      return bars;
    }

    function updateSelection() {
      const selected = ssidField.value;
      networkList.querySelectorAll('.network-item').forEach(function(item) {
        item.setAttribute('aria-pressed', item.dataset.ssid === selected ? 'true' : 'false');
      });
    }

    function selectNetwork(ssid) {
      ssidField.value = ssid;
      updateSelection();
      setStatus(t('scan.selected', { ssid: ssid }));
      passwordField.focus();
    }

    function renderNetworks(networks) {
      lastNetworks = networks;
      networkList.innerHTML = '';
      if (!networks.length) {
        networkList.hidden = true;
        setStatus(t('scan.none'));
        return;
      }
      networks.forEach(function(network) {
        const item = document.createElement('button');
        item.type = 'button';
        item.className = 'network-item';
        item.dataset.ssid = network.ssid;
        item.setAttribute('aria-pressed', 'false');
        item.disabled = formBusy;

        const name = document.createElement('span');
        name.className = 'network-name';
        name.textContent = network.ssid;

        const meta = document.createElement('span');
        meta.className = 'network-meta';
        meta.appendChild(makeSignalBars(network.rssi));
        if (network.auth !== 0) {
          const lock = document.createElement('span');
          lock.className = 'lock';
          lock.textContent = '🔒';
          lock.title = t('scan.locked');
          meta.appendChild(lock);
        }

        item.appendChild(name);
        item.appendChild(meta);
        item.addEventListener('click', function() {
          selectNetwork(network.ssid);
        });
        networkList.appendChild(item);
      });
      networkList.hidden = false;
      updateSelection();
      const selected = ssidField.value;
      if (selected && networks.some(function(network) { return network.ssid === selected; })) {
        setStatus(t('scan.selected', { ssid: selected }));
      } else {
        setStatus(t('scan.found', { count: networkCountLabel(networks.length) }));
      }
    }

    async function scanNetworks() {
      scanState = 'scanning';
      setScanning(true);
      setStatus(t('scan.scanning'));
      try {
        const response = await fetch('/scan', { cache: 'no-store' });
        if (!response.ok) {
          throw new Error('HTTP ' + response.status);
        }
        const data = await response.json();
        const networks = Array.isArray(data.networks) ? data.networks : [];
        scanState = 'done';
        renderNetworks(networks);
      } catch (error) {
        scanState = 'error';
        networkList.hidden = true;
        setStatus(t('scan.error'));
      } finally {
        setScanning(false);
      }
    }

    function updateDynamicTexts() {
      updatePasswordToggleLabel();
      updateSubmitLabel();
      setScanning(scanning);
      if (scanState === 'scanning') {
        setStatus(t('scan.scanning'));
      } else if (scanState === 'error') {
        setStatus(t('scan.error'));
      } else if (scanState === 'done') {
        if (lastNetworks.length) {
          renderNetworks(lastNetworks);
        } else {
          setStatus(t('scan.none'));
        }
      } else {
        setStatus(t('scan.initial'));
      }
    }

    passwordToggle.addEventListener('click', function() {
      const visible = passwordField.type === 'password';
      passwordField.type = visible ? 'text' : 'password';
      passwordToggle.setAttribute('aria-pressed', visible ? 'true' : 'false');
      updatePasswordToggleLabel();
    });

    form.addEventListener('submit', function() {
      setFormBusy(true);
    });

    window.addEventListener('pageshow', function(event) {
      if (event.persisted) {
        setFormBusy(false);
      }
    });

    document.addEventListener('scanbox:localechange', updateDynamicTexts);

    ssidField.addEventListener('input', updateSelection);
    scanButton.addEventListener('click', scanNetworks);
    scanNetworks();
  </script>
)rawliteral";
