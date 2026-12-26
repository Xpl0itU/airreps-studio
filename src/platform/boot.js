/*
 * The start-up script. `build.ts` puts it inline at the top of index.html, so it is there
 * even when nothing else arrives. It shows the first screen in the reader's language,
 * repairs a start that failed, and explains itself when it can't.
 *
 * It only reloads by itself while the app has never been on screen: no earbuds can be connected
 * yet. Old JavaScript on purpose (the build checks it): a browser that is too old for Studio
 * still has to say so.
 */
(function () {
  var TEXTS = __BOOT_TEXTS__; // { en: { "boot.retry": "Try again", … }, zh: … }
  var HTML_LANG = __BOOT_HTML_LANG__; // { en: "en", zh: "zh-CN" }
  var AUTO = __BOOT_AUTO__; // false in `vite dev`, where a failed start is a typo

  var TRIES_KEY = "studio.boot";
  var SAVED_COPIES = "studio-shell-"; // name prefix of the caches sw.js makes
  var FIRST_RETRY_S = 3;
  var SECOND_RETRY_S = 20; // a deploy takes about 75 s to reach every server
  var PATIENCE_MS = 5000;
  var SLOW_MS = 15000;
  var GIVE_UP_AFTER_LOAD_MS = 8000;

  var isMounted = false;
  var isFailed = false;
  var isRepairing = false;
  var isWaiting = false; // for the server to answer again
  var nextStep = 0; // the timer of the next repair
  var round = 0; // goes up when the app arrives: a repair that began before must not reload it
  var reason = ""; // why the page is not there
  var pendingStyles = [];
  var scripts = {}; // address: its running download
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
  /** Whether this comes true, and in time. Never rejects. */
  function succeeds(job) {
    return Promise.race([job, wait(PATIENCE_MS)]).then(Boolean, function () { return false; });
  }

  /** One of Studio's own scripts and styles, not one that an extension or antivirus put in. */
  function isOurs(url) {
    return url.indexOf(location.href.split(/[?#]/)[0].replace(/[^/]*$/, "assets/")) === 0;
  }

  /** How often this visit failed to start, and why. Throws when storage is blocked. */
  function readTries() {
    var stored = (sessionStorage.getItem(TRIES_KEY) || "0|").split("|");
    return { count: +stored[0] || 0, why: stored.slice(1).join("|") };
  }

  /**
   * Fetches a script again, and whoever asks for it meanwhile waits for the same download. One
   * that the browser has stored whole stays, unless it is the one that failed: when the
   * connection drops, many parts fail together, and all of Studio once for each is too much.
   */
  function fetchScript(url, hasFailed) {
    if (scripts[url]) return scripts[url];
    var get = function (cache) {
      return fetch(url, { cache: cache }).then(function (r) {
        // To its end: the browser stores it only then.
        return r.arrayBuffer().then(function () {
          return r.ok && /javascript/.test(r.headers.get("content-type"));
        });
      });
    };
    // "reload" replaces what the browser has stored under this name.
    var again = function (isGood) { return isGood || get("reload"); };
    return (scripts[url] = (hasFailed ? again() : get("force-cache").then(again)).catch(noop).then(function () {
      delete scripts[url];
    }));
  }

  /** The scripts of this page, and `failed`. Without it the page itself never started: any of them may be bad. */
  function refetch(failed) {
    var nodes = document.querySelectorAll("script[type=module][src],link[rel=modulepreload]");
    var urls = [].map.call(nodes, function (n) { return n.src || n.href; });
    var all = (failed || []).concat(urls).map(function (url) {
      return fetchScript(url, !failed || failed.indexOf(url) >= 0);
    });
    return Promise.race([Promise.all(all), wait(10000)]).then(noop);
  }

  /** Resolves to whether the worker and all it saved are gone. */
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
    return succeeds(Promise.all([workers, copies]).then(function () { return true; }));
  }

  function serverAnswers() {
    return succeeds(fetch("./version.json", { cache: "no-store" }).then(function (r) { return r.ok; }));
  }

  /** Without internet the saved copy is all there is: it is only removed when the server answers. */
  function forgetSavedCopyIfOnline() {
    return serverAnswers().then(function (ok) { return ok && forgetSavedCopy(); });
  }

  function repair() {
    if (isMounted || isRepairing) return;
    var mine = round;
    var reload = function () { if (mine === round) location.reload(); };
    setRepairing(true);
    isWaiting = false;
    clearTimeout(nextStep);
    serverAnswers().then(function (ok) {
      if (ok) return forgetSavedCopy().then(function () { return refetch(); }).then(reload, reload);
      // The offline worker opens the saved copy. Without it, a reload would put the browser's own
      // error page in the place of this one.
      if (navigator.serviceWorker && navigator.serviceWorker.controller) return reload();
      if (mine === round) waitForServer();
    });
  }

  function setRepairing(on) {
    isRepairing = on;
    var retry = document.getElementById("boot-retry");
    if (!retry) return;
    // Not `disabled`: the keyboard would lose its place.
    retry.setAttribute("aria-disabled", on);
    retry.style.opacity = on ? 0.6 : 1;
  }

  function waitForServer() {
    setRepairing(false);
    isWaiting = true;
    if (!document.getElementById("boot-status")) showHelp("failed");
    document.getElementById("boot-status").textContent = texts["boot.noAnswer"];
    countDown(SECOND_RETRY_S);
  }

  function failed(why) {
    if (isMounted || isFailed || !AUTO) return;
    isFailed = true;
    reason = why;
    if (!("noModule" in document.createElement("script")) || !Object.hasOwn) return showHelp("old");
    var tries = null;
    try {
      tries = readTries();
      sessionStorage.setItem(TRIES_KEY, tries.count + 1 + "|" + why);
    } catch (e) {}
    // First time: quietly, the first screen still says that Studio is starting. Second time:
    // explain, and try once more. After that, and without a way to count, only by hand.
    if (tries && tries.count === 0) return void (nextStep = setTimeout(repair, FIRST_RETRY_S * 1000));
    showHelp("failed");
    if (tries && tries.count === 1) countDown(SECOND_RETRY_S);
  }

  /** The app took itself off the screen. Earbuds may be connected: only a person may reload. */
  function crashed(why) {
    if (!isMounted) return failed(why);
    isMounted = false;
    isFailed = true;
    reason = why;
    showHelp("crashed");
  }

  function countDown(seconds) {
    var line = document.getElementById("boot-countdown");
    if (!line) return;
    clearTimeout(nextStep);
    line.textContent = seconds ? texts["boot.countdown"].replace("{s}", seconds) : "";
    if (seconds) nextStep = setTimeout(countDown, 1000, seconds - 1);
    else repair();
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
  function showHelp(kind) {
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
    var retry = button(texts["boot.retry"], true, repair);
    retry.id = "boot-retry";
    actions.appendChild(retry);
    actions.appendChild(button(texts["boot.copy"], false, copyDetails));
    var status = document.createElement("p");
    status.id = "boot-status";
    status.setAttribute("role", "status");
    status.style.cssText = "margin:18px 0 0;font-size:14px";
    var countdown = document.createElement("p");
    countdown.id = "boot-countdown";
    countdown.style.cssText = "margin:0;font-size:14px";
    message.appendChild(title);
    message.appendChild(body);
    box.appendChild(message);
    box.appendChild(actions);
    box.appendChild(status);
    box.appendChild(countdown);
    document.documentElement.style.background = "#151515";
    // The header stays, so people see where they are.
    for (var at = root.lastElementChild; at && at.tagName !== "HEADER"; at = root.lastElementChild) root.removeChild(at);
    root.appendChild(box);
  }

  function copyDetails(b) {
    var version = document.querySelector("meta[name=studio-version]");
    var details = [
      "AirReps Studio " + (version ? version.content : ""),
      reason,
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
    isRepairing = false;
    isWaiting = false;
    round++;
    clearTimeout(nextStep);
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
      if (node && node.tagName === "SCRIPT" && isOurs(node.src)) failed("script missing: " + node.src);
      else if (node && node.rel === "stylesheet" && isOurs(node.href)) restoreStyle(node);
      else if (e.message) lastError = e.message + " " + (e.filename || "") + ":" + (e.lineno || "");
    },
    true
  );
  window.addEventListener("load", function () {
    setTimeout(function () { failed("no first screen after load"); }, GIVE_UP_AFTER_LOAD_MS);
  });
  window.addEventListener("online", function () { if (isWaiting) repair(); });
  setTimeout(function () {
    if (!AUTO || isMounted || isFailed) return;
    reason = "still loading";
    showHelp("slow");
  }, SLOW_MS);

  // `/?reset=1`, for support: a fresh start without the saved copy. Settings stay. main.tsx waits
  // for it, so that the page never reloads under an app that is already in use.
  if (/[?&]reset(=|&|$)/.test(location.search)) {
    window.studioBoot.resetting = forgetSavedCopyIfOnline().then(function (gone) {
      var rest = location.search.slice(1).split("&").filter(function (p) { return p.split("=")[0] !== "reset"; });
      var address = location.pathname + (rest.length ? "?" + rest.join("&") : "") + location.hash;
      try { sessionStorage.setItem("studio.reset", gone ? "done" : "failed"); } catch (e) {}
      if (!gone) return history.replaceState(null, "", address);
      location.replace(address);
      return new Promise(noop); // the page is on its way out
    });
  }
})();
