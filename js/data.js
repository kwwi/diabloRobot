export const QUALITY = {
  common: { id: "common", name: "普通", color: "#d5ddd6", sockets: 0, affixes: 0, mul: 1 },
  uncommon: { id: "uncommon", name: "精良", color: "#7dcc7a", sockets: 1, affixes: 1, mul: 1.15 },
  rare: { id: "rare", name: "稀有", color: "#6aa8ff", sockets: 1, affixes: 2, mul: 1.35 },
  legend: { id: "legend", name: "传说", color: "#f0a14a", sockets: 2, affixes: 3, mul: 1.65 },
};

export const SLOTS = [
  { id: "weapon", name: "武器" },
  { id: "armor", name: "胸甲" },
  { id: "ring", name: "戒指" },
  { id: "amulet", name: "护符" },
];

export const BASE_ITEMS = {
  weapon: [
    { name: "守脉短刃", atk: 6, def: 0, hp: 0, crit: 0.02, speed: 0 },
    { name: "熔纹长剑", atk: 9, def: 0, hp: 0, crit: 0.03, speed: 0 },
    { name: "裂岩战斧", atk: 12, def: 1, hp: 4, crit: 0.01, speed: -0.04 },
  ],
  armor: [
    { name: "旅人皮甲", atk: 0, def: 4, hp: 12, crit: 0, speed: 0 },
    { name: "铜鳞胸甲", atk: 0, def: 7, hp: 18, crit: 0, speed: -0.02 },
    { name: "余烬法袍", atk: 2, def: 3, hp: 10, crit: 0.02, speed: 0.02 },
  ],
  ring: [
    { name: "铜环", atk: 2, def: 1, hp: 4, crit: 0.03, speed: 0 },
    { name: "脉纹戒", atk: 1, def: 2, hp: 8, crit: 0.02, speed: 0.02 },
  ],
  amulet: [
    { name: "石坠", atk: 1, def: 1, hp: 10, crit: 0.01, speed: 0 },
    { name: "烬心坠", atk: 3, def: 0, hp: 6, crit: 0.04, speed: 0 },
  ],
};

export const AFFIXES = [
  { id: "atk", name: "攻击", apply: (it, v) => { it.atk += v; }, roll: (lv) => 1 + Math.floor(lv * 0.6) },
  { id: "def", name: "防御", apply: (it, v) => { it.def += v; }, roll: (lv) => 1 + Math.floor(lv * 0.45) },
  { id: "hp", name: "生命", apply: (it, v) => { it.hp += v; }, roll: (lv) => 4 + lv * 2 },
  { id: "crit", name: "暴击", apply: (it, v) => { it.crit += v; }, roll: (lv) => 0.02 + lv * 0.004 },
  { id: "speed", name: "移速", apply: (it, v) => { it.speed += v; }, roll: () => 0.04 },
];

export const LEGEND_NAMES = {
  weapon: ["脉火裁断", "守夜人"],
  armor: ["不熄胸铠", "回廊守衣"],
  ring: ["双脉环"],
  amulet: ["地心余温"],
};

export const GEMS = {
  red: { id: "red", name: "赤烬晶", stat: "atk", color: "#e07050" },
  blue: { id: "blue", name: "玄岩晶", stat: "def", color: "#6aa8ff" },
  green: { id: "green", name: "翠脉晶", stat: "hp", color: "#6fbf73" },
};

export const GEM_RANKS = [
  { rank: 1, name: "碎屑", mul: 1 },
  { rank: 2, name: "残晶", mul: 2.2 },
  { rank: 3, name: "完整", mul: 4 },
  { rank: 4, name: "辉晶", mul: 7 },
];

export const SKILLS = [
  { id: "slash", name: "裂刃", cd: 0.38, mp: 0, range: 1.35 },
  { id: "cleave", name: "横扫", cd: 4.2, mp: 8, range: 1.7 },
  { id: "bolt", name: "烬弹", cd: 2.4, mp: 12, range: 7 },
  { id: "dash", name: "闪步", cd: 5.0, mp: 10, range: 2.6 },
];

export const ENEMY_TYPES = {
  crawler: { id: "crawler", name: "灰烬爬虫", hp: 28, atk: 6, def: 1, speed: 2.5, radius: 0.32, xp: 12, gold: 4, ranged: false, color: "#8a6a4a" },
  guard: { id: "guard", name: "熔甲卫", hp: 70, atk: 11, def: 6, speed: 1.45, radius: 0.4, xp: 24, gold: 8, ranged: false, color: "#b5683a" },
  caster: { id: "caster", name: "余烬术士", hp: 40, atk: 9, def: 2, speed: 1.7, radius: 0.34, xp: 22, gold: 7, ranged: true, color: "#c45a3a" },
  elite: { id: "elite", name: "裂脉精英", hp: 140, atk: 16, def: 8, speed: 1.8, radius: 0.48, xp: 55, gold: 20, ranged: false, color: "#e0a04a", elite: true },
  boss: { id: "boss", name: "熔核守望", hp: 520, atk: 20, def: 10, speed: 1.35, radius: 0.72, xp: 180, gold: 80, ranged: false, color: "#ff7a3a", boss: true },
};

export function xpToLevel(level) {
  return Math.floor(40 + level * 28 + level * level * 6);
}

export function gemBonus(gem) {
  const rank = GEM_RANKS[gem.rank - 1];
  if (gem.type === "red") return { atk: Math.round(2 * rank.mul), def: 0, hp: 0 };
  if (gem.type === "blue") return { atk: 0, def: Math.round(2 * rank.mul), hp: 0 };
  return { atk: 0, def: 0, hp: Math.round(8 * rank.mul) };
}

let nextId = 1;
export function uid() {
  nextId += 1;
  return nextId;
}

function pick(arr) {
  return arr[Math.floor(Math.random() * arr.length)];
}

function rollQuality(level, forceMin) {
  const r = Math.random();
  let q = "common";
  if (r > 0.55) q = "uncommon";
  if (r > 0.82) q = "rare";
  if (r > 0.96) q = "legend";
  const order = ["common", "uncommon", "rare", "legend"];
  if (forceMin && order.indexOf(q) < order.indexOf(forceMin)) q = forceMin;
  if (level >= 6 && q === "common" && Math.random() < 0.25) q = "uncommon";
  return QUALITY[q];
}

export function makeItem(level, slot, forceQuality) {
  const q = forceQuality ? QUALITY[forceQuality] : rollQuality(level);
  const base = { ...pick(BASE_ITEMS[slot]) };
  const scale = 1 + (level - 1) * 0.12;
  const item = {
    id: uid(),
    kind: "item",
    slot,
    name: base.name,
    quality: q.id,
    level,
    atk: Math.round(base.atk * scale * q.mul),
    def: Math.round(base.def * scale * q.mul),
    hp: Math.round(base.hp * scale * q.mul),
    crit: +(base.crit * q.mul).toFixed(3),
    speed: base.speed,
    affixes: [],
    sockets: Array.from({ length: q.sockets }, () => null),
  };
  const used = new Set();
  for (let i = 0; i < q.affixes; i++) {
    let aff = pick(AFFIXES);
    let guard = 0;
    while (used.has(aff.id) && guard++ < 8) aff = pick(AFFIXES);
    used.add(aff.id);
    const v = aff.roll(level);
    aff.apply(item, v);
    const shown = aff.id === "crit" || aff.id === "speed" ? `${Math.round(v * 100)}%` : Math.round(v);
    item.affixes.push(`${aff.name} +${shown}`);
  }
  if (q.id === "legend") item.name = pick(LEGEND_NAMES[slot]);
  return item;
}

export function makeGem(rank = 1, type) {
  const t = type || pick(["red", "blue", "green"]);
  return { id: uid(), kind: "gem", type: t, rank };
}

export function itemLabel(item) {
  return `${QUALITY[item.quality].name}·${item.name}`;
}

export function gemLabel(gem) {
  return `${GEM_RANKS[gem.rank - 1].name}${GEMS[gem.type].name}`;
}
