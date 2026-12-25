/*
 * The start-up script. `build.ts` puts it inline at the top of index.html, so it is there
 * even when nothing else arrives. It shows the first screen in the reader's language,
 * repairs a start that failed, and explains itself when it can't.
 *
 * It only acts by itself while the app has never been on screen: no earbuds can be connected
 * yet, so a reload is safe. Old JavaScript on purpose (the build checks it): a browser that is too old
 * for Studio still has to say so.
 */
(function () {
  var TEXTS = __BOOT_TEXTS__; // { en: { "boot.retry": "Try again", … }, zh: … }
  var HTML_LANG = __BOOT_HTML_LANG__; // { en: "en", zh: "zh-CN" }
  var AUTO = __BOOT_AUTO__; // false in `vite dev`, where a failed start is a typo

  var TRIES_KEY = "studio.boot";
  var SAVED_COPIES = "studio-shell-"; // name prefix of the caches sw.js makes
  var FIRST_RETRY_S = 3;
  var SECOND_RETRY_S = 20; // a deploy takes about 75 s to reach every server
  var SLOW_MS = 15000;
  var GIVE_UP_AFTER_LOAD_MS = 8000;

  var isMounted = false;
  var isFailed = false;
  var pendingStyles = [];
  var lastError = "";
  var texts = TEXTS[pickLocale()];

  /** Same rule as `detectInitialLocale` in i18n.tsx; a test compares the two. */
  function pickLocale() {
    try {
      var saved = localStorage.getItem("airreps.locale");
      if (saved && TEXTS.hasOwnProperty(saved)) return saved;
    } catch (e) {}
    var tags = [navigator.language].concat([].slice.call(navigator.languages || []));
    for (var i = 0; i < tags.length; i++) {
      var primary = String(tags[i] || "").toLowerCase().split("-")[0];
      for (var id in TEXTS) if (id.toLowerCase().split("-")[0] === primary) return id;
    }
    return "en";
  }

  function paint() {
    document.documentElement.lang = HTML_LANG[pickLocale()];
    var nodes = document.querySelectorAll("[data-text]");
    for (var i = 0; i < nodes.length; i++) nodes[i].textContent = texts[nodes[i].getAttribute("data-text")];
    // A link into a section or a demo doesn't lead to the start page.
    if (/[?&](demo|tab)(=|&|$)/.test(location.search)) {
      document.getElementById("boot-hero").style.display = "none";
      document.getElementById("boot-section").style.display = "block";
    }
  }

  function noop() {}
  function wait(ms) {
    return new Promise(function (done) {
      setTimeout(done, ms);
    });
  }

  /** How often this visit failed to start, and why. Throws when storage is blocked. */
  function readTries() {
    var stored = (sessionStorage.getItem(TRIES_KEY) || "0|").split("|");
    return { count: +stored[0] || 0, why: stored.slice(1).join("|") };
  }

  function refetch(more) {
    var nodes = document.querySelectorAll("script[type=module][src],link[rel=modulepreload]");
    var urls = (more || []).concat([].map.call(nodes, function (n) { return n.src || n.href; }));
    var all = Promise.all(
      urls.map(function (url) {
        // "reload" replaces what the browser has stored under this name.
        return fetch(url, { cache: "reload" }).catch(noop);
      })
    );
    return Promise.race([all, wait(10000)]).then(noop);
  }

  function forgetSavedCopy() {
    var workers = navigator.serviceWorker
      ? navigator.serviceWorker.getRegistrations().then(function (all) {
          return Promise.all(all.map(function (r) { return r.unregister(); }));
        })
      : null;
    var copies = window.caches
      ? caches.keys().then(function (names) {
          return Promise.all(
            names.map(function (name) {
              return name.indexOf(SAVED_COPIES) === 0 ? caches.delete(name) : null;
            })
          );
        })
      : null;
    return Promise.all([workers, copies]).then(noop, noop);
  }

  /** Without internet the saved copy is all there is: it is only removed when the server answers. */
  function forgetSavedCopyIfOnline() {
    var answer = fetch("./version.json", { cache: "no-store" }).then(function (r) { return r.ok; });
    return Promise.race([answer, wait(5000)]).then(function (ok) {
      return ok ? forgetSavedCopy() : undefined;
    }, noop);
  }

  function repair() {
    var again = function () { location.reload(); };
    forgetSavedCopyIfOnline().then(function () { return refetch(); }).then(again, again);
  }

  function failed(why) {
    if (isMounted || isFailed || !AUTO) return;
    isFailed = true;
    if (!("noModule" in document.createElement("script")) || !Object.hasOwn) return showHelp("old", why);
    var tries = null;
    try {
      tries = readTries();
      sessionStorage.setItem(TRIES_KEY, tries.count + 1 + "|" + why);
    } catch (e) {}
    // First time: quietly, the first screen still says that Studio is starting. Second time:
    // explain, and try once more. After that, and without a way to count, only by hand.
    if (tries && tries.count === 0) return void setTimeout(repair, FIRST_RETRY_S * 1000);
    showHelp("failed", why);
    if (tries && tries.count === 1) countDown(SECOND_RETRY_S);
  }

  /** The app took itself off the screen. Earbuds may be connected: only a person may reload. */
  function crashed(why) {
    if (!isMounted) return failed(why);
    isMounted = false;
    isFailed = true;
    showHelp("crashed", why);
  }

  function countDown(seconds) {
    var line = document.getElementById("boot-countdown");
    if (!line || isMounted) return;
    if (seconds <= 0) return repair();
    line.textContent = texts["boot.countdown"].replace("{s}", seconds);
    setTimeout(countDown, 1000, seconds - 1);
  }

  function button(label, primary, onClick) {
    var b = document.createElement("button");
    b.type = "button";
    b.textContent = label;
    b.style.cssText =
      "font-family:inherit;font-size:15px;font-weight:600;min-height:44px;padding:0 20px;border-radius:12px;cursor:pointer;" +
      (primary
        ? "border:0;background:#ec645d;color:#1a0f0e"
        : "border:1px solid rgba(255,255,255,.16);background:rgba(255,255,255,.05);color:#f3f2ef");
    b.onclick = function () { onClick(b); };
    return b;
  }

  /** Styled by itself: the stylesheet may be the very thing that is missing. */
  function showHelp(kind, why) {
    var root = document.getElementById("root");
    if (!root || isMounted) return;
    // A stylesheet that never answers keeps the page blank, this message included.
    var links = document.querySelectorAll("link[rel=stylesheet]");
    for (var i = 0; i < links.length; i++) {
      if (links[i].sheet) continue;
      pendingStyles.push(links[i]);
      links[i].parentNode.removeChild(links[i]);
    }
    var box = document.createElement("div");
    box.style.cssText =
      "box-sizing:border-box;max-width:560px;margin:0 auto;padding:14vh 24px 48px;" +
      "font:400 16px/1.55 Geist,system-ui,sans-serif;color:#a8a7a3";
    // Read out at once. Not the countdown: that would be read out every second.
    var message = document.createElement("div");
    message.setAttribute("role", "alert");
    var title = document.createElement("h1");
    title.textContent = texts["boot." + kind + "Title"];
    title.style.cssText = "margin:0 0 10px;font-size:24px;line-height:1.25;font-weight:600;color:#f3f2ef";
    var body = document.createElement("p");
    body.textContent = texts["boot." + kind + "Body"];
    body.style.cssText = "margin:0 0 22px";
    var actions = document.createElement("div");
    actions.style.cssText = "display:flex;flex-wrap:wrap;gap:10px";
    actions.appendChild(button(texts["boot.retry"], true, function (b) { b.disabled = true; b.style.opacity = 0.6; repair(); }));
    actions.appendChild(button(texts["boot.copy"], false, function (b) { copyDetails(b, why); }));
    var countdown = document.createElement("p");
    countdown.id = "boot-countdown";
    countdown.style.cssText = "margin:18px 0 0;font-size:14px";
    message.appendChild(title);
    message.appendChild(body);
    box.appendChild(message);
    box.appendChild(actions);
    box.appendChild(countdown);
    document.documentElement.style.background = "#151515";
    // The header stays, so people see where they are.
    for (var at = root.lastElementChild; at && at.tagName !== "HEADER"; at = root.lastElementChild) root.removeChild(at);
    root.appendChild(box);
  }

  function copyDetails(b, why) {
    var version = document.querySelector("meta[name=studio-version]");
    var details = [
      "AirReps Studio " + (version ? version.content : ""),
      why,
      lastError,
      navigator.userAgent,
      new Date().toISOString()
    ].filter(Boolean).join("\n");
    var done = function () { b.textContent = texts["boot.copied"]; };
    var byHand = function () { prompt(texts["boot.copy"], details); };
    if (navigator.clipboard) navigator.clipboard.writeText(details).then(done, byHand);
    else byHand();
  }

  /** A stylesheet can be fetched again without a reload, even while earbuds are connected. */
  function restoreStyle(link) {
    var tries = +(link.getAttribute("data-tries") || 0);
    if (tries === 3) return;
    setTimeout(function () {
      fetch(link.href, { cache: "reload" }).catch(noop).then(function () {
        var copy = link.cloneNode();
        copy.setAttribute("data-tries", tries + 1);
        if (link.parentNode) link.parentNode.replaceChild(copy, link);
      });
    }, 1000 * Math.pow(4, tries));
  }

  function mounted() {
    isMounted = true;
    pendingStyles.forEach(function (link) { document.head.appendChild(link); });
    pendingStyles = [];
    try { sessionStorage.removeItem(TRIES_KEY); } catch (e) {}
  }

  var trouble = "";
  try { trouble = readTries().why; } catch (e) {}
  window.studioBoot = {
    paint: paint,
    mounted: mounted,
    crashed: crashed,
    refetch: refetch,
    forgetSavedCopy: forgetSavedCopy,
    trouble: trouble
  };

  window.addEventListener(
    "error",
    function (e) {
      var node = e.target;
      if (node && node.tagName === "SCRIPT") failed("script missing: " + node.src);
      else if (node && node.tagName === "LINK" && node.rel === "stylesheet") restoreStyle(node);
      else if (e.message) lastError = e.message + " " + (e.filename || "") + ":" + (e.lineno || "");
    },
    true
  );
  window.addEventListener("load", function () {
    setTimeout(function () { failed("no first screen after load"); }, GIVE_UP_AFTER_LOAD_MS);
  });
  setTimeout(function () {
    if (AUTO && !isMounted && !isFailed) showHelp("slow", "still loading");
  }, SLOW_MS);

  // `/?reset=1`, for support: a fresh start without the saved copy. Settings stay.
  if (/[?&]reset(=|&|$)/.test(location.search)) {
    forgetSavedCopyIfOnline().then(function () {
      var rest = location.search.slice(1).split("&").filter(function (p) { return p.split("=")[0] !== "reset"; });
      try { sessionStorage.setItem("studio.reset", "1"); } catch (e) {}
      location.replace(location.pathname + (rest.length ? "?" + rest.join("&") : "") + location.hash);
    });
  }
})();
