const KEY = "camo-tracker-cw";
const TOTAL = 35;

// progress[mode][arme] = [nombre de camos débloqués (0-5) par catégorie]
let state = load();
let mode = "mp";
let current = null; // arme ouverte

function clean(data) {
  const s = { progress: { mp: {}, zm: {} }, custom: {} };
  for (const m of ["mp", "zm"]) {
    for (const [w, v] of Object.entries(data?.progress?.[m] ?? {})) {
      if (Array.isArray(v)) s.progress[m][w] = v.map(n => Math.min(5, Math.max(0, Number(n) | 0)));
    }
  }
  for (const c of Object.keys(CLASSES)) {
    const list = data?.custom?.[c];
    if (Array.isArray(list)) s.custom[c] = list.filter(w => typeof w === "string");
  }
  return s;
}
function load() {
  try { return clean(JSON.parse(localStorage.getItem(KEY))); }
  catch { return clean(null); }
}
function save() { localStorage.setItem(KEY, JSON.stringify(state)); }

const weapons = c => [...CLASSES[c], ...(state.custom[c] ?? [])];
const levels = w => state.progress[mode][w] ?? Array(7).fill(0);
const count = w => levels(w).reduce((a, b) => a + b, 0);
const goldIn = c => weapons(c).filter(w => count(w) === TOTAL).length;
// Diamant : autant d'armes en or que la classe compte d'armes de base.
const isDiamond = c => goldIn(c) >= CLASSES[c].length;

function el(tag, props = {}, ...children) {
  const node = Object.assign(document.createElement(tag), props);
  node.append(...children);
  return node;
}
function bar(value, max) {
  return el("progress", { value, max });
}

function render() {
  const app = document.getElementById("app");
  const info = MODES[mode];
  document.getElementById("modes").replaceChildren(...Object.entries(MODES).map(([id, m]) =>
    el("button", { textContent: m.label, className: id === mode ? "active" : "", onclick: () => { mode = id; render(); } })));
  app.replaceChildren(...(current ? weaponView(info) : listView(info)));
}

function listView(info) {
  const names = Object.keys(CLASSES);
  const all = names.flatMap(weapons);
  const done = all.reduce((a, w) => a + count(w), 0);
  const diamonds = names.filter(isDiamond).length;

  const summary = el("section", { className: "summary" },
    el("strong", { textContent: diamonds === names.length ? `${info.master} débloqué !` : `Objectif : ${info.master}` }),
    bar(done, all.length * TOTAL),
    el("small", { textContent: `${done} / ${all.length * TOTAL} camos · ${all.filter(w => count(w) === TOTAL).length} armes ${info.gold} · ${diamonds} / ${names.length} classes ${info.diamond}` }));

  const sections = names.map(c => el("section", {},
    el("h2", {},
      c,
      el("span", { className: isDiamond(c) ? "badge diamond" : "badge",
        textContent: isDiamond(c) ? info.diamond : `${Math.min(goldIn(c), CLASSES[c].length)}/${CLASSES[c].length} ${info.gold}` })),
    el("div", { className: "grid" },
      ...weapons(c).map(w => el("button", {
        className: count(w) === TOTAL ? "card gold" : "card",
        onclick: () => { current = { name: w, cls: c }; render(); scrollTo(0, 0); },
      }, el("b", { textContent: w }), bar(count(w), TOTAL), el("small", { textContent: `${count(w)}/${TOTAL}` }))),
      el("button", { className: "card add", textContent: "+ Ajouter une arme", onclick: () => addWeapon(c) }))));

  return [summary, ...sections];
}

function weaponView(info) {
  const { name, cls } = current;
  const lv = levels(name);
  const head = el("section", { className: "summary" },
    el("button", { textContent: "← Retour", onclick: () => { current = null; render(); } }),
    el("h2", {}, name, el("span", { className: count(name) === TOTAL ? "badge gold" : "badge",
      textContent: count(name) === TOTAL ? info.gold : `${count(name)}/${TOTAL}` })),
    bar(count(name), TOTAL),
    el("div", { className: "actions" },
      el("button", { textContent: "Tout cocher", onclick: () => setLevels(name, Array(7).fill(5)) }),
      el("button", { textContent: "Réinitialiser", onclick: () => {
        if (confirm(`Effacer la progression ${info.label} de ${name} ?`)) setLevels(name, Array(7).fill(0));
      } })));

  if (state.custom[cls]?.includes(name)) {
    head.querySelector(".actions").append(el("button", { textContent: "Supprimer l'arme", onclick: () => removeWeapon(cls, name) }));
  }
  if (cls === "Lanceurs") {
    head.append(el("p", { className: "warn", textContent: "Attention : certains défis des lanceurs diffèrent en jeu. Les paliers affichés sont les paliers génériques, non vérifiés pour cette classe." }));
  }

  const cats = info.categories.map(([cat, challenge, camos, goals], i) => el("section", {},
    el("h3", { textContent: `${cat} (${lv[i]}/5)` }),
    el("div", { className: "camos" }, ...camos.map((camo, t) => el("button", {
      className: t < lv[i] ? "camo done" : "camo",
      ariaPressed: String(t < lv[i]),
      // Les paliers se débloquent dans l'ordre : retoucher le dernier coché l'annule.
      onclick: () => setLevels(name, lv.map((v, j) => j !== i ? v : (v === t + 1 ? t : t + 1))),
    }, el("b", { textContent: camo }), el("small", { textContent: challenge.replace("{n}", goals[t]) }))))));

  return [head, ...cats];
}

function setLevels(name, values) {
  state.progress[mode][name] = values;
  save();
  render();
}

function addWeapon(cls) {
  const name = prompt(`Nom de la nouvelle arme (${cls}) :`)?.trim();
  if (!name) return;
  if (Object.keys(CLASSES).flatMap(weapons).some(w => w.toLowerCase() === name.toLowerCase())) {
    alert("Cette arme existe déjà.");
    return;
  }
  (state.custom[cls] ??= []).push(name);
  save();
  render();
}

function removeWeapon(cls, name) {
  if (!confirm(`Supprimer ${name} et sa progression ?`)) return;
  state.custom[cls] = state.custom[cls].filter(w => w !== name);
  delete state.progress.mp[name];
  delete state.progress.zm[name];
  current = null;
  save();
  render();
}

document.getElementById("export").onclick = () => {
  const url = URL.createObjectURL(new Blob([JSON.stringify(state)], { type: "application/json" }));
  el("a", { href: url, download: "camo-tracker-sauvegarde.json" }).click();
  URL.revokeObjectURL(url);
};
const file = document.getElementById("file");
document.getElementById("import").onclick = () => file.click();
file.onchange = async () => {
  try {
    const data = JSON.parse(await file.files[0].text());
    if (!data?.progress) throw new Error();
    if (confirm("Remplacer la progression actuelle par cette sauvegarde ?")) {
      state = clean(data);
      current = null;
      save();
      render();
    }
  } catch {
    alert("Fichier de sauvegarde invalide.");
  }
  file.value = "";
};

render();
if ("serviceWorker" in navigator) navigator.serviceWorker.register("sw.js").catch(() => {});
