import { GEMS, GEM_RANKS, QUALITY, SKILLS, SLOTS, gemBonus, gemLabel, itemLabel, xpToLevel } from "./data.js";

function $(id) {
  return document.getElementById(id);
}

function qualityClass(q) {
  return { common: "q-common", uncommon: "q-uncommon", rare: "q-rare", legend: "q-legend" }[q] || "q-common";
}

function itemHtml(item) {
  const socks = item.sockets.map((g) => (g ? gemLabel(g) : "空孔")).join(" · ") || "无孔";
  return `<div class="name ${qualityClass(item.quality)}">${itemLabel(item)}</div>
    <div class="affix">攻 ${item.atk} · 防 ${item.def} · 生命 ${item.hp} · 暴击 ${Math.round(item.crit * 100)}%</div>
    <div class="affix">${item.affixes.join(" / ") || "无额外词缀"}</div>
    <div class="affix">${socks}</div>`;
}

export function bindUi(game, hooks) {
  $("btn-new").onclick = () => hooks.newGame();
  $("btn-continue").onclick = () => hooks.continueGame();
  $("btn-inv").onclick = () => game.togglePanel("inv");
  $("btn-char").onclick = () => game.togglePanel("char");
  $("btn-gem").onclick = () => game.togglePanel("gem");
  $("btn-potion").onclick = () => game.usePotion();
  document.querySelectorAll(".skill[data-skill]").forEach((btn) => {
    btn.onclick = () => game.useSkill(Number(btn.dataset.skill));
  });
  document.querySelectorAll(".close").forEach((btn) => {
    btn.onclick = () => { game.pausedPanel = null; };
  });
  $("btn-fuse").onclick = () => {
    $("gem-msg").textContent = game.fuseSelected();
    refreshPanels(game, true);
  };
  $("btn-socket").onclick = () => {
    $("gem-msg").textContent = game.socketSelected();
    refreshPanels(game, true);
  };
  $("modal-ok").onclick = () => hooks.modalOk();
}

export function syncUi(game) {
  const title = $("title-screen");
  const hud = $("hud");
  if (game.state === "title") {
    title.classList.remove("hidden");
    hud.classList.add("hidden");
    $("btn-continue").disabled = !game.hasSave();
  } else {
    title.classList.add("hidden");
    hud.classList.remove("hidden");
  }

  if (!game.player) return;
  const p = game.player;
  $("hp-fill").style.width = `${(p.hp / p.maxHp) * 100}%`;
  $("mp-fill").style.width = `${(p.mp / p.maxMp) * 100}%`;
  $("xp-fill").style.width = `${(p.xp / xpToLevel(p.level)) * 100}%`;
  $("hp-text").textContent = `生命 ${Math.max(0, Math.ceil(p.hp))} / ${p.maxHp}`;
  $("mp-text").textContent = `灵息 ${Math.ceil(p.mp)} / ${p.maxMp}`;
  $("xp-text").textContent = `经验 ${p.xp} / ${xpToLevel(p.level)}`;
  $("level-label").textContent = `等级 ${p.level}`;
  $("gold-label").textContent = `余烬币 ${p.gold}`;
  $("potion-label").textContent = `药剂 ${p.potions}`;

  if (game.state === "hub") {
    $("place-label").textContent = "守脉营地";
    $("run-progress").textContent = `已完成试炼 ${p.clears} 次 · 下次深度 ${p.runDepth}`;
  } else if (game.state === "dungeon") {
    $("place-label").textContent = `熔脉回廊 · 第 ${game.floor} 层`;
    $("run-progress").textContent = game.floor < 3
      ? `清剿 ${game.kills}/${game.killsNeeded}${game.exitOpen ? " · 阶梯已开" : ""}`
      : (game.bossDead ? "守望已倒下" : "击败熔核守望");
  } else {
    $("place-label").textContent = "熔脉回廊";
  }

  $("hint").textContent = game.hintT > 0 ? game.hint : "";
  $("combat-log").innerHTML = game.logs.map((l) => `<div>${l.text}</div>`).join("");

  document.querySelectorAll(".skill[data-skill]").forEach((btn) => {
    const i = Number(btn.dataset.skill);
    const cd = p.cds[i];
    const max = SKILLS[i].cd;
    btn.querySelector(".cd").style.height = `${(cd / max) * 100}%`;
  });

  $("panel-inv").classList.toggle("hidden", game.pausedPanel !== "inv");
  $("panel-char").classList.toggle("hidden", game.pausedPanel !== "char");
  $("panel-gem").classList.toggle("hidden", game.pausedPanel !== "gem");
  if (game.pausedPanel) refreshPanels(game);

  const modal = $("modal");
  if (game.modal) {
    modal.classList.remove("hidden");
    $("modal-title").textContent = game.modal.title;
    $("modal-body").textContent = game.modal.body;
  } else {
    modal.classList.add("hidden");
  }
}

let lastPanelKey = "";

function panelKey(game) {
  const p = game.player;
  if (!p) return "";
  return JSON.stringify({
    panel: game.pausedPanel,
    inv: p.inv.map((it) => it.id),
    equip: SLOTS.map((s) => p.equip[s.id]?.id || 0),
    gems: p.gems.map((g) => g.id),
    sockets: SLOTS.map((s) => (p.equip[s.id]?.sockets || []).map((g) => g?.id || 0)),
    selected: game.selectedGem,
    hp: Math.ceil(p.hp),
    atk: p.atk,
    def: p.def,
    level: p.level,
  });
}

function refreshPanels(game, force = false) {
  const key = panelKey(game);
  if (!force && key === lastPanelKey) return;
  lastPanelKey = key;
  const p = game.player;
  if (!p) return;
  $("equip-slots").innerHTML = SLOTS.map((slot) => {
    const it = p.equip[slot.id];
    if (!it) return `<div class="slot empty" data-unequip="${slot.id}">${slot.name}：空</div>`;
    return `<div class="slot" data-unequip="${slot.id}">${slot.name}${itemHtml(it)}</div>`;
  }).join("");
  $("inv-grid").innerHTML = p.inv.length
    ? p.inv.map((it) => `<div class="item-card" data-equip="${it.id}">${itemHtml(it)}</div>`).join("")
    : `<p class="muted">背包是空的。击败敌人后靠近掉落物即可拾取。</p>`;

  $("equip-slots").querySelectorAll("[data-unequip]").forEach((el) => {
    el.onclick = () => game.unequip(el.dataset.unequip);
  });
  $("inv-grid").querySelectorAll("[data-equip]").forEach((el) => {
    el.onclick = () => game.equipItem(Number(el.dataset.equip));
  });

  let gemAtk = 0, gemDef = 0, gemHp = 0;
  for (const slot of SLOTS) {
    const it = p.equip[slot.id];
    if (!it) continue;
    for (const g of it.sockets) {
      if (!g) continue;
      const b = gemBonus(g);
      gemAtk += b.atk; gemDef += b.def; gemHp += b.hp;
    }
  }
  $("char-sheet").innerHTML = `
    <div class="stat-row"><span>等级</span><span>${p.level}</span></div>
    <div class="stat-row"><span>生命</span><span>${Math.ceil(p.hp)} / ${p.maxHp}</span></div>
    <div class="stat-row"><span>灵息</span><span>${Math.ceil(p.mp)} / ${p.maxMp}</span></div>
    <div class="stat-row"><span>攻击</span><span>${p.atk}</span></div>
    <div class="stat-row"><span>防御</span><span>${p.def}</span></div>
    <div class="stat-row"><span>暴击</span><span>${Math.round(p.crit * 100)}%</span></div>
    <div class="stat-row"><span>移速</span><span>${p.speed.toFixed(2)}</span></div>
    <div class="stat-row"><span>脉晶加成</span><span>攻${gemAtk} 防${gemDef} 生命${gemHp}</span></div>
    <p class="muted">升级会提升基础生命、攻击与防御。装备与脉晶会叠加在这些数值上。</p>
  `;

  $("gem-list").innerHTML = p.gems.length
    ? p.gems.map((g) => {
      const b = gemBonus(g);
      const bonus = b.atk ? `攻击 +${b.atk}` : b.def ? `防御 +${b.def}` : `生命 +${b.hp}`;
      return `<div class="gem-card ${game.selectedGem === g.id ? "selected" : ""}" data-gem="${g.id}">
        <div class="name" style="color:${GEMS[g.type].color}">${gemLabel(g)}</div>
        <div class="affix">${GEM_RANKS[g.rank - 1].name} · ${bonus}</div>
      </div>`;
    }).join("")
    : `<p class="muted">还没有脉晶。试炼中的精英与守望更容易掉落。</p>`;
  $("gem-list").querySelectorAll("[data-gem]").forEach((el) => {
    el.onclick = () => {
      game.selectedGem = Number(el.dataset.gem);
      refreshPanels(game, true);
    };
  });
}
