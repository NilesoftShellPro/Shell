// Theme toggle, mobile navigation and search. No dependencies.
(function () {
	var root = document.documentElement;
	var BASE = "{{base}}";

	// Theme: follows the system until the toggle is used, then remembered.
	var dark = matchMedia("(prefers-color-scheme: dark)");
	function current() { return root.dataset.theme || (dark.matches ? "dark" : "light"); }
	var toggle = document.querySelector(".theme-toggle");
	function label() { toggle.setAttribute("aria-label", "Switch to " + (current() === "dark" ? "light" : "dark") + " theme"); toggle.title = toggle.getAttribute("aria-label"); }
	toggle.addEventListener("click", function () {
		var next = current() === "dark" ? "light" : "dark";
		root.dataset.theme = next;
		try { localStorage.setItem("theme", next); } catch (e) {}
		label();
	});
	dark.addEventListener("change", label);
	label();

	// Navigation drawer on narrow screens.
	var navBtn = document.querySelector(".nav-toggle");
	function setNav(open) { document.body.classList.toggle("nav-open", open); navBtn.setAttribute("aria-expanded", String(open)); }
	navBtn.addEventListener("click", function () { setNav(!document.body.classList.contains("nav-open")); });
	document.addEventListener("keydown", function (e) {
		if (e.key !== "Escape" || !document.body.classList.contains("nav-open")) return;
		var inside = document.getElementById("sidebar").contains(document.activeElement);
		setNav(false);
		if (inside) navBtn.focus();
	});
	var active = document.querySelector('.sidebar [aria-current="page"]');
	if (active) active.scrollIntoView({ block: "nearest" });

	// Search over page titles, headings and text (search.json, loaded on first use).
	var input = document.getElementById("search");
	var list = document.getElementById("search-results");
	var index = null, loading = false, failed = false, results = [], sel = -1;
	function load() {
		if (index || loading) return;
		loading = true;
		failed = false;
		fetch(BASE + "search.json").then(function (r) {
			if (!r.ok) throw new Error(r.status);
			return r.json();
		}).then(function (d) {
			d.forEach(function (e) { e.lt = e.t.toLowerCase(); e.lp = e.p.toLowerCase(); e.lb = (e.b || "").toLowerCase(); });
			index = d;
			loading = false;
			if (document.activeElement === input) run();
		}).catch(function () {
			// The next focus or keystroke tries again.
			loading = false;
			failed = true;
			if (document.activeElement === input) run();
		});
	}
	function esc(s) { return s.replace(/[&<>"]/g, function (c) { return { "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;" }[c]; }); }
	function reEsc(s) { return s.replace(/[.*+?^${}()|[\]\\]/g, "\\$&"); }

	// Title matches keep their own order and come first; matches that need the body follow.
	function rank(e, q, terms) {
		var t = e.lt, head = t + " " + e.lp, all = head + " " + e.lb, inHead = true, s = 0;
		for (var i = 0; i < terms.length; i++) {
			if (all.indexOf(terms[i]) < 0) return null;
			if (head.indexOf(terms[i]) < 0) inHead = false;
		}
		if (inHead) {
			if (t === q) s += 100; else if (t.indexOf(q) === 0) s += 50; else if (t.indexOf(q) >= 0) s += 20;
			if (!e.p) s += 10;
			return { e: e, tier: 1, s: s - t.length / 100 };
		}
		terms.forEach(function (w) {
			if (t.indexOf(w) >= 0) s += 10;
			if (new RegExp("(^|[^a-z0-9])" + reEsc(w)).test(e.lb)) s += 3;
			s += Math.min(e.lb.split(w).length - 1, 2);
		});
		if (terms.length > 1 && e.lb.indexOf(q) >= 0) s += 10;
		// Equal scores keep the sidebar order, so the "Start here" pages come first.
		return { e: e, tier: 0, s: s };
	}

	// A short piece of the body around the place where the most terms are, with the terms marked.
	function snippet(e, terms) {
		var best = -1, most = 0;
		terms.forEach(function (w) {
			var at = e.lb.indexOf(w);
			if (at < 0) return;
			var near = e.lb.slice(Math.max(0, at - 40), at + 80);
			var n = terms.filter(function (o) { return near.indexOf(o) >= 0; }).length;
			if (n > most) { most = n; best = at; }
		});
		if (best < 0) return "";
		var from = Math.max(0, best - 30), to = Math.min(e.b.length, best + 70);
		if (from > 0) { var sp = e.b.indexOf(" ", from); if (sp >= 0 && sp < best) from = sp + 1; }
		if (to < e.b.length) { var end = e.b.lastIndexOf(" ", to); if (end > best) to = end; }
		var re = new RegExp("(" + terms.slice().sort(function (a, b) { return b.length - a.length; }).map(reEsc).join("|") + ")", "i");
		var html = e.b.slice(from, to).split(re).map(function (part, i) {
			return i % 2 ? "<mark>" + esc(part) + "</mark>" : esc(part);
		}).join("");
		return '<span class="snippet">' + (from > 0 ? "..." : "") + html + (to < e.b.length ? "..." : "") + "</span>";
	}

	function show(html) {
		list.innerHTML = html;
		list.hidden = false;
		input.setAttribute("aria-expanded", "true");
	}
	function run() {
		var q = input.value.trim().toLowerCase().replace(/\s+/g, " ");
		var terms = q.split(" ").filter(Boolean);
		results = [];
		sel = -1;
		if (!terms.length) { close(); return; }
		if (!index) { show('<li class="empty">' + (failed ? "Search could not be loaded. Type again to retry." : "Loading...") + "</li>"); return; }
		results = index.map(function (e) { return rank(e, q, terms); }).filter(Boolean)
			.sort(function (a, b) { return b.tier - a.tier || b.s - a.s; }).slice(0, 12);
		sel = results.length ? 0 : -1;
		show(results.length
			? results.map(function (r, i) {
				return '<li role="option" aria-selected="' + (i === sel) + '"><a href="' + esc(r.e.u) + '">' + esc(r.e.t) + (r.e.p ? "<small>" + esc(r.e.p) + "</small>" : "") + snippet(r.e, terms) + "</a></li>";
			}).join("")
			: '<li class="empty">No matches</li>');
		list.scrollTop = 0;
	}
	function close() { list.hidden = true; input.setAttribute("aria-expanded", "false"); }
	function move(d) {
		if (list.hidden || !results.length) return;
		sel = (sel + d + results.length) % results.length;
		[].forEach.call(list.children, function (li, i) { li.setAttribute("aria-selected", String(i === sel)); });
		list.children[sel].scrollIntoView({ block: "nearest" });
	}
	input.addEventListener("focus", function () { load(); if (input.value) run(); });
	input.addEventListener("input", function () { load(); run(); });
	input.addEventListener("keydown", function (e) {
		if (e.key === "ArrowDown") { e.preventDefault(); move(1); }
		else if (e.key === "ArrowUp") { e.preventDefault(); move(-1); }
		else if (e.key === "Enter" && !list.hidden && results[sel]) { location.href = results[sel].e.u; close(); }
		else if (e.key === "Escape") { input.value = ""; close(); input.blur(); }
	});
	// A result on the current page only moves to its anchor, so close the list here.
	list.addEventListener("click", function (e) { if (e.target.closest("a")) { close(); input.blur(); } });
	// Keep focus in the input while a result is clicked.
	list.addEventListener("mousedown", function (e) { e.preventDefault(); });
	input.addEventListener("blur", close);
	document.addEventListener("keydown", function (e) {
		if (e.key === "/" && document.activeElement !== input && !/INPUT|TEXTAREA/.test(document.activeElement.tagName)) { e.preventDefault(); input.focus(); }
	});
})();

// Download links. The pages name a fixed release, so they still work when GitHub can't be reached;
// this points them at the newest one.
//   a[data-latest-beta="file"]   the file in the newest beta (empty: the beta's release page)
//   a[data-latest-beta-text]     its text becomes the beta's version
//   [data-latest-beta-version]   its text becomes the beta's version
//   [data-latest-stable-version="Version {v}"]  its text becomes this, with {v} the stable version
//   .beta-offer                  hidden when the newest stable is newer than the newest beta
(function () {
	var sel = "a[data-latest-beta], [data-latest-beta-version], [data-latest-stable-version], .beta-offer";
	if (!document.querySelector(sel) || !window.fetch) return;
	fetch("https://api.github.com/repos/NilesoftShellPro/Shell/releases?per_page=20")
		.then(function (r) { return r.ok ? r.json() : []; })
		.then(function (list) {
			var beta = null, stable = null, stableFirst = false;
			for (var i = 0; i < list.length; i++) {
				var r = list[i];
				if (r.draft) continue;
				if (r.prerelease) { if (!beta) beta = r; }
				else if (!stable) { stable = r; if (!beta) stableFirst = true; }
			}
			var each = function (q, f) { [].forEach.call(document.querySelectorAll(q), f); };
			var version = function (r) { return r.tag_name.replace(/^v/, ""); };
			if (stable) each("[data-latest-stable-version]", function (el) {
				el.textContent = (el.getAttribute("data-latest-stable-version") || "{v}").replace("{v}", version(stable));
			});
			if (stableFirst) each(".beta-offer", function (el) { el.hidden = true; });
			if (!beta) return;
			each("[data-latest-beta-version]", function (el) { el.textContent = version(beta); });
			each("a[data-latest-beta]", function (a) {
				var file = a.getAttribute("data-latest-beta");
				if (!file) {
					a.href = beta.html_url;
					if (a.hasAttribute("data-latest-beta-text")) a.textContent = version(beta);
					return;
				}
				for (var j = 0; j < beta.assets.length; j++)
					if (beta.assets[j].name === file) { a.href = beta.assets[j].browser_download_url; return; }
			});
		})
		.catch(function () {});
})();

// 404 page: offer the page whose address matches the one asked for, such as an old
// /docs/... link or one ending in .html.
(function () {
	var box = document.querySelector(".suggest");
	if (!box || !window.fetch) return;
	var BASE = "{{base}}";
	var path = decodeURIComponent(location.pathname);
	if (path.indexOf(BASE) === 0) path = path.slice(BASE.length);
	var want = path.replace(/^\/+/, "").replace(/^docs(\/|$)/, "").replace(/(\/index)?(\.html?)?\/*$/, "").toLowerCase();
	var last = want.split("/").pop();
	fetch(BASE + "search.json").then(function (r) { return r.json(); }).then(function (index) {
		var pages = index.filter(function (e) { return !e.p; });
		var slug = function (e) { return e.u.slice(BASE.length).replace(/\/$/, "").toLowerCase(); };
		var hit = pages.filter(function (e) { return slug(e) === want; })[0]
			|| (last && pages.filter(function (e) { return slug(e).split("/").pop() === last; })[0]);
		if (!hit) return;
		var a = document.createElement("a");
		a.href = hit.u; a.textContent = hit.t;
		box.textContent = "Were you looking for ";
		box.appendChild(a);
		box.appendChild(document.createTextNode("?"));
		box.hidden = false;
	}).catch(function () {});
})();
