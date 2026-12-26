/* Native C++ storage and analysis bridge. The synchronous requests are limited to
   the local loopback service; the cached view never makes calls while dragging. */
window.GeneAppStorage = (() => {
  const session = (globalThis.crypto?.randomUUID?.() || Date.now() + '-' + Math.random().toString(36).slice(2));
  let state = {};
  function showFailure() {
    const root = document.getElementById('geneapp-visual-v10');
    if (!root || root.querySelector('#ga-service-error')) return;
    const el = document.createElement('div');
    el.id = 'ga-service-error';
    el.setAttribute('role', 'alert');
    el.style.cssText = 'padding:10px;color:#fff;background:#a12b36;text-align:center;font-size:13px';
    el.textContent = 'Сервис GeneApp недоступен / GeneApp service unavailable';
    root.prepend(el);
  }
  function request(path, value) {
    try {
      const xhr = new XMLHttpRequest();
      xhr.open(value === undefined ? 'GET' : 'POST', path, false);
      xhr.setRequestHeader('X-GeneApp', '1');
      if (value !== undefined) xhr.setRequestHeader('Content-Type', 'application/json');
      xhr.send(value === undefined ? null : JSON.stringify(value));
      if (xhr.status !== 200) throw Error('GeneApp: ' + xhr.status);
      const error = document.getElementById('ga-service-error');
      if (error) error.remove();
      return JSON.parse(xhr.responseText);
    } catch (error) {
      if (path !== '/api/project/check') showFailure();
      throw error;
    }
  }
  try { state = request('/api/storage'); } catch (error) { showFailure(); }
  return {
    session, request,
    getItem(key) { return Object.prototype.hasOwnProperty.call(state, key) ? JSON.stringify(state[key]) : null; },
    setItem(key, text) {
      const value = JSON.parse(text);
      if (JSON.stringify(state[key]) === JSON.stringify(value)) return;
      request('/api/storage', {key, value});
      state[key] = value;
    }
  };
})();
