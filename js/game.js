import {
  ENEMY_TYPES, GEMS, GEM_RANKS, QUALITY, SKILLS, SLOTS,
  gemBonus, gemLabel, itemLabel, makeGem, makeItem, uid, xpToLevel,
} from "./data.js";
import { TILE, canStand, findPath, makeDungeon, makeHub, tileAt } from "./world.js";

const SAVE_KEY = "jinmai-walker-save-v1";

function dist(a, b) {
  return Math.hypot(a.x - b.x, a.y - b.y);
}

function clamp(v, a, b) {
  return Math.max(a, Math.min(b, v));
}

function angTo(a, b) {
  return Math.atan2(b.y - a.y, b.x - a.x);
}

export class Game {
  constructor() {
    this.state = "title";
    this.keys = new Set();
    this.mouse = { x: 0, y: 0, world: { x: 0, y: 0 }, down: false, button: 0 };
    this.cam = { x: 0, y: 0 };
    this.logs = [];
    this.hint = "";
    this.hintT = 0;
    this.floaters = [];
    this.fx = [];
    this.projectiles = [];
    this.selectedGem = null;
    this.pausedPanel = null;
    this.modal = null;
    this.time = 0;
    this.shake = 0;
    this.resetRunFields();
  }

  resetRunFields() {
    this.map = makeHub();
    this.enemies = [];
    this.loot = [];
    this.floor = 0;
    this.killsNeeded = 0;
    this.kills = 0;
    this.exitOpen = false;
    this.bossDead = false;
  }

  hasSave() {
    return !!localStorage.getItem(SAVE_KEY);
  }

  newGame() {
    this.player = this.makePlayer();
    this.resetRunFields();
    this.placePlayer(this.map.spawn);
    this.recomputeStats(true);
    this.state = "hub";
    this.log("你回到守脉营地。走近北侧裂隙，开始熔脉试炼。");
    this.setHint("WASD 移动，走近裂隙按 E 进入试炼");
    this.save();
  }

  loadGame() {
    const raw = localStorage.getItem(SAVE_KEY);
    if (!raw) return this.newGame();
    try {
      const data = JSON.parse(raw);
      this.player = data.player;
      this.player.path = [];
      this.player.cds = [0, 0, 0, 0];
      this.player.iframes = 0;
      this.player.attackLock = 0;
      this.resetRunFields();
      this.placePlayer(this.map.spawn);
      this.state = "hub";
      this.log("进度已读取。营地篝火仍在燃烧。");
      this.recomputeStats(true);
    } catch {
      this.newGame();
    }
  }

  makePlayer() {
    const p = {
      x: 0, y: 0, r: 0.3,
      level: 1, xp: 0, gold: 0, potions: 3,
      baseHp: 90, baseMp: 50, baseAtk: 8, baseDef: 3,
      hp: 90, mp: 50, maxHp: 90, maxMp: 50,
      atk: 8, def: 3, crit: 0.05, speed: 3.1,
      facing: 0,
      inv: [],
      gems: [makeGem(1, "red"), makeGem(1, "green")],
      equip: { weapon: null, armor: null, ring: null, amulet: null },
      path: [],
      cds: [0, 0, 0, 0],
      iframes: 0,
      attackLock: 0,
      dashT: 0,
      runDepth: 1,
      clears: 0,
    };
    p.equip.weapon = makeItem(1, "weapon", "uncommon");
    p.equip.armor = makeItem(1, "armor", "common");
    return p;
  }

  save() {
    if (!this.player) return;
    const player = { ...this.player, path: [], cds: [0, 0, 0, 0] };
    localStorage.setItem(SAVE_KEY, JSON.stringify({ player }));
  }

  recomputeStats(fill) {
    const p = this.player;
    let atk = p.baseAtk + (p.level - 1) * 2;
    let def = p.baseDef + (p.level - 1);
    let hp = p.baseHp + (p.level - 1) * 14;
    let mp = p.baseMp + (p.level - 1) * 6;
    let crit = 0.05;
    let speed = 3.1;
    for (const slot of SLOTS) {
      const it = p.equip[slot.id];
      if (!it) continue;
      atk += it.atk; def += it.def; hp += it.hp; crit += it.crit; speed += it.speed;
      for (const gem of it.sockets) {
        if (!gem) continue;
        const b = gemBonus(gem);
        atk += b.atk; def += b.def; hp += b.hp;
      }
    }
    p.maxHp = hp;
    p.maxMp = mp;
    p.atk = atk;
    p.def = def;
    p.crit = clamp(crit, 0, 0.6);
    p.speed = clamp(speed, 2.2, 4.4);
    if (fill) {
      p.hp = p.maxHp;
      p.mp = p.maxMp;
    } else {
      p.hp = Math.min(p.hp, p.maxHp);
      p.mp = Math.min(p.mp, p.maxMp);
    }
  }

  placePlayer(pos) {
    this.player.x = pos.x;
    this.player.y = pos.y;
    this.player.path = [];
    this.cam.x = pos.x;
    this.cam.y = pos.y;
  }

  log(text) {
    this.logs.unshift({ text, t: this.time });
    this.logs = this.logs.slice(0, 8);
  }

  setHint(text, dur = 4) {
    this.hint = text;
    this.hintT = dur;
  }

  floater(x, y, text, color) {
    this.floaters.push({ x, y, text, color, life: 0.9 });
  }

  startRun() {
    this.floor = 1;
    this.enterFloor(1);
    this.state = "dungeon";
    this.log(`熔脉试炼开始：第 ${this.player.runDepth} 层深度。`);
    this.save();
  }

  enterFloor(floor) {
    this.floor = floor;
    this.map = makeDungeon(floor, this.player.runDepth);
    this.placePlayer(this.map.spawn);
    this.loot = [];
    this.projectiles = [];
    this.fx = [];
    this.kills = 0;
    this.exitOpen = false;
    this.bossDead = false;
    this.enemies = [];
    const depth = this.player.runDepth;
    const rooms = this.map.rooms.slice(1);
    if (floor < 3) {
      rooms.forEach((room, idx) => {
        const count = 2 + floor + Math.min(2, depth - 1);
        for (let i = 0; i < count; i++) {
          const type = this.pickEnemyType(floor, idx === rooms.length - 1 && i === 0);
          this.spawnEnemy(type, room.x + 1 + Math.random() * (room.w - 2), room.y + 1 + Math.random() * (room.h - 2));
        }
      });
      this.killsNeeded = Math.max(6, Math.ceil(this.enemies.length * 0.7));
      this.setHint(`第 ${floor} 层：击败 ${this.killsNeeded} 名敌人以开启下行阶梯`);
    } else {
      rooms.slice(0, -1).forEach((room) => {
        for (let i = 0; i < 2 + floor; i++) {
          this.spawnEnemy(this.pickEnemyType(floor, false), room.x + 1 + Math.random() * (room.w - 2), room.y + 1 + Math.random() * (room.h - 2));
        }
      });
      const last = this.map.rooms[this.map.rooms.length - 1];
      this.spawnEnemy("boss", last.x + last.w / 2, last.y + last.h / 2);
      this.killsNeeded = 1;
      this.setHint("最深层：击败熔核守望");
    }
    this.recomputeStats(false);
    this.player.hp = Math.min(this.player.maxHp, this.player.hp + 20);
  }

  pickEnemyType(floor, wantElite) {
    if (wantElite && floor >= 2) return "elite";
    const r = Math.random();
    if (floor === 1) return r < 0.7 ? "crawler" : "guard";
    if (r < 0.4) return "crawler";
    if (r < 0.75) return "guard";
    return "caster";
  }

  spawnEnemy(type, x, y) {
    const base = ENEMY_TYPES[type];
    const lv = this.player.level + this.floor - 1 + (this.player.runDepth - 1) * 2;
    const scale = 1 + (lv - 1) * 0.14;
    const e = {
      id: uid(),
      type,
      name: base.name,
      x, y,
      r: base.radius,
      hp: Math.round(base.hp * scale),
      maxHp: Math.round(base.hp * scale),
      atk: Math.round(base.atk * scale),
      def: Math.round(base.def * scale),
      speed: base.speed,
      xp: Math.round(base.xp * scale),
      gold: Math.round(base.gold * scale),
      ranged: base.ranged,
      color: base.color,
      elite: !!base.elite,
      boss: !!base.boss,
      facing: 0,
      cd: 0.4 + Math.random(),
      hurt: 0,
      alive: true,
    };
    if (!canStand(this.map, e.x, e.y, e.r)) {
      e.x = this.map.spawn.x + 1;
      e.y = this.map.spawn.y;
    }
    this.enemies.push(e);
  }

  update(dt) {
    this.time += dt;
    if (this.hintT > 0) this.hintT -= dt;
    this.shake = Math.max(0, this.shake - dt * 8);
    this.floaters.forEach((f) => { f.life -= dt; f.y -= dt * 0.6; });
    this.floaters = this.floaters.filter((f) => f.life > 0);
    this.fx.forEach((f) => { f.life -= dt; });
    this.fx = this.fx.filter((f) => f.life > 0);

    if (this.state !== "hub" && this.state !== "dungeon") return;
    if (this.pausedPanel || this.modal) return;

    const p = this.player;
    p.iframes = Math.max(0, p.iframes - dt);
    p.attackLock = Math.max(0, p.attackLock - dt);
    p.dashT = Math.max(0, p.dashT - dt);
    p.cds = p.cds.map((c) => Math.max(0, c - dt));
    p.mp = Math.min(p.maxMp, p.mp + dt * 4.5);
    if (this.state === "hub") p.hp = Math.min(p.maxHp, p.hp + dt * 8);

    this.movePlayer(dt);
    this.updateEnemies(dt);
    this.updateProjectiles(dt);
    this.tryPickupNearby();
    this.checkInteract();
    this.updateCamera(dt);

    if (p.hp <= 0) this.onDeath();
  }

  movePlayer(dt) {
    const p = this.player;
    let mx = 0;
    let my = 0;
    if (this.keys.has("w") || this.keys.has("arrowup")) my -= 1;
    if (this.keys.has("s") || this.keys.has("arrowdown")) my += 1;
    if (this.keys.has("a") || this.keys.has("arrowleft")) mx -= 1;
    if (this.keys.has("d") || this.keys.has("arrowright")) mx += 1;
    if (mx || my) {
      p.path = [];
      const len = Math.hypot(mx, my) || 1;
      mx /= len; my /= len;
      // isometric-friendly: screen WASD maps closer to iso axes
      const ix = (mx + my);
      const iy = (my - mx);
      this.stepActor(p, ix, iy, p.speed * (p.dashT > 0 ? 2.4 : 1), dt);
      p.facing = Math.atan2(iy, ix);
    } else if (p.path.length) {
      const t = p.path[0];
      const d = dist(p, t);
      if (d < 0.12) p.path.shift();
      else {
        const ix = (t.x - p.x) / d;
        const iy = (t.y - p.y) / d;
        this.stepActor(p, ix, iy, p.speed, dt);
        p.facing = Math.atan2(iy, ix);
      }
    }
  }

  stepActor(actor, dx, dy, speed, dt) {
    const nx = actor.x + dx * speed * dt;
    const ny = actor.y + dy * speed * dt;
    if (canStand(this.map, nx, actor.y, actor.r)) actor.x = nx;
    if (canStand(this.map, actor.x, ny, actor.r)) actor.y = ny;
  }

  updateEnemies(dt) {
    const p = this.player;
    for (const e of this.enemies) {
      if (!e.alive) continue;
      e.hurt = Math.max(0, e.hurt - dt);
      e.cd = Math.max(0, e.cd - dt);
      const d = dist(e, p);
      const aggro = e.boss ? 12 : 8.5;
      if (d < aggro) {
        e.facing = angTo(e, p);
        if (e.ranged && d > 2.2 && d < 6.5) {
          if (e.cd <= 0) {
            this.projectiles.push({
              x: e.x, y: e.y, vx: Math.cos(e.facing) * 5.2, vy: Math.sin(e.facing) * 5.2,
              dmg: e.atk, life: 1.6, from: "enemy", color: "#ff8844",
            });
            e.cd = 1.8;
          }
        } else if (d > e.r + p.r + (e.ranged ? 2.4 : 0.15)) {
          this.stepActor(e, Math.cos(e.facing), Math.sin(e.facing), e.speed, dt);
        } else if (e.cd <= 0 && !e.ranged) {
          this.hurtPlayer(e.atk, e);
          e.cd = e.boss ? 1.15 : 1.05;
          if (e.boss) this.bossPulse(e);
        } else if (e.cd <= 0 && e.ranged) {
          this.hurtPlayer(Math.round(e.atk * 0.7), e);
          e.cd = 1.2;
        }
      }
    }
  }

  bossPulse(e) {
    if (Math.random() < 0.45) {
      this.fx.push({ kind: "ring", x: e.x, y: e.y, r: 0.4, max: 2.6, life: 0.45, dmg: Math.round(e.atk * 0.8) });
      this.setHint("熔核守望释放震波！");
    }
    if (this.enemies.filter((x) => x.alive && !x.boss).length < 3 && Math.random() < 0.35) {
      this.spawnEnemy("crawler", e.x + 1.2, e.y);
      this.log("熔核守望召来灰烬爬虫。");
    }
  }

  updateProjectiles(dt) {
    for (const b of this.projectiles) {
      b.life -= dt;
      b.x += b.vx * dt;
      b.y += b.vy * dt;
      if (!canStand(this.map, b.x, b.y, 0.08)) b.life = 0;
      if (b.from === "player") {
        for (const e of this.enemies) {
          if (e.alive && dist(b, e) < e.r + 0.18) {
            this.hurtEnemy(e, b.dmg, true);
            b.life = 0;
            break;
          }
        }
      } else if (dist(b, this.player) < this.player.r + 0.16) {
        this.hurtPlayer(b.dmg);
        b.life = 0;
      }
    }
    this.projectiles = this.projectiles.filter((b) => b.life > 0);

    for (const f of this.fx) {
      if (f.kind === "ring" && !f.hit) {
        f.r += (f.max - 0.4) * dt / 0.45;
        if (dist(f, this.player) < f.r && dist(f, this.player) > f.r - 0.45) {
          this.hurtPlayer(f.dmg);
          f.hit = true;
        }
      }
    }
  }

  hurtPlayer(raw, src) {
    const p = this.player;
    if (p.iframes > 0 || p.hp <= 0) return;
    const dmg = Math.max(1, Math.round(raw * (1 - p.def / (p.def + 36))));
    p.hp -= dmg;
    p.iframes = 0.38;
    this.shake = 0.35;
    this.floater(p.x, p.y, `-${dmg}`, "#ff8a8a");
    if (src) this.log(`${src.name} 击中你，造成 ${dmg} 伤害`);
  }

  hurtEnemy(e, raw, skill) {
    if (!e.alive) return;
    const p = this.player;
    let dmg = raw * (1 - e.def / (e.def + 30));
    const crit = Math.random() < p.crit;
    if (crit) dmg *= 1.7;
    dmg = Math.max(1, Math.round(dmg));
    e.hp -= dmg;
    e.hurt = 0.15;
    this.floater(e.x, e.y, crit ? `${dmg}!` : `${dmg}`, crit ? "#ffe08a" : "#ffffff");
    if (e.hp <= 0) this.killEnemy(e);
    else if (skill) this.shake = Math.max(this.shake, 0.12);
  }

  killEnemy(e) {
    e.alive = false;
    e.hp = 0;
    this.kills += 1;
    this.gainXp(e.xp);
    this.player.gold += e.gold;
    this.floater(e.x, e.y, `+${e.gold}币`, "#f0c27a");
    this.dropLoot(e);
    this.log(`击败 ${e.name}`);
    if (e.boss) {
      this.bossDead = true;
      this.exitOpen = true;
      this.loot.push({ id: uid(), kind: "chest", x: e.x, y: e.y + 0.6, taken: false });
      this.setHint("守望倒下。打开宝箱，再走回营地裂隙。");
      this.log("熔核守望被击败。试炼宝箱出现了。");
    } else if (this.floor < 3 && this.kills >= this.killsNeeded && !this.exitOpen) {
      this.exitOpen = true;
      this.setHint("下行阶梯已开启，前往最深处的金色阶梯");
      this.log("下行阶梯开启。");
    }
  }

  dropLoot(e) {
    const depth = this.player.runDepth;
    const lv = this.player.level + this.floor - 1;
    if (Math.random() < 0.35) this.loot.push({ id: uid(), kind: "potion", x: e.x, y: e.y });
    const dropChance = e.boss ? 1 : e.elite ? 0.9 : 0.38 + depth * 0.03;
    if (Math.random() < dropChance) {
      const slot = SLOTS[Math.floor(Math.random() * SLOTS.length)].id;
      const force = e.boss ? "rare" : e.elite ? "uncommon" : null;
      const item = makeItem(Math.max(1, lv), slot, force);
      this.loot.push({ id: uid(), kind: "item", x: e.x + 0.2, y: e.y, item });
    }
    if (e.boss || e.elite || Math.random() < 0.16) {
      this.loot.push({ id: uid(), kind: "gem", x: e.x - 0.2, y: e.y + 0.15, gem: makeGem(1) });
    }
  }

  gainXp(n) {
    const p = this.player;
    p.xp += n;
    this.floater(p.x, p.y - 0.4, `+${n}经验`, "#e6d27a");
    while (p.xp >= xpToLevel(p.level)) {
      p.xp -= xpToLevel(p.level);
      p.level += 1;
      this.recomputeStats(true);
      this.log(`升到 ${p.level} 级！`);
      this.setHint(`等级提升：${p.level}`);
    }
  }

  tryPickupNearby() {
    const p = this.player;
    for (const drop of this.loot) {
      if (drop.taken) continue;
      if (dist(p, drop) > 0.7) continue;
      this.pickup(drop);
    }
  }

  pickup(drop) {
    if (!drop || drop.taken) return;
    const p = this.player;
    if (drop.kind === "potion") {
      p.potions += 1;
      drop.taken = true;
      this.log("拾取回复药剂");
    } else if (drop.kind === "gem") {
      p.gems.push(drop.gem);
      drop.taken = true;
      this.log(`拾取 ${gemLabel(drop.gem)}`);
    } else if (drop.kind === "item") {
      if (p.inv.length >= 24) {
        this.setHint("背包已满");
        return;
      }
      p.inv.push(drop.item);
      drop.taken = true;
      this.log(`拾取 ${itemLabel(drop.item)}`);
    } else if (drop.kind === "chest") {
      drop.taken = true;
      this.openRewardChest();
    }
    this.loot = this.loot.filter((d) => !d.taken);
  }

  openRewardChest() {
    const p = this.player;
    const lv = p.level + 2;
    const item = makeItem(lv, SLOTS[Math.floor(Math.random() * 4)].id, p.runDepth > 1 ? "legend" : "rare");
    const gem = makeGem(Math.min(3, 1 + Math.floor(p.runDepth / 2)));
    if (p.inv.length < 24) p.inv.push(item);
    p.gems.push(gem);
    p.gold += 40 + p.runDepth * 20;
    this.gainXp(60 + p.runDepth * 20);
    this.log(`宝箱：${itemLabel(item)}、${gemLabel(gem)}`);
    this.modal = {
      title: "试炼完成",
      body: `你清剿了熔脉回廊。获得 ${itemLabel(item)}、${gemLabel(gem)}。下一轮深度将提升。`,
      action: "finish",
    };
  }

  finishRun() {
    this.player.clears += 1;
    this.player.runDepth += 1;
    this.resetRunFields();
    this.placePlayer(this.map.spawn);
    this.recomputeStats(true);
    this.state = "hub";
    this.player.potions = Math.max(this.player.potions, 3);
    this.log("你带着战利品回到营地。可以镶嵌脉晶，再入裂隙。");
    this.setHint("走近裂隙按 E 再次进入试炼，按 G 打开脉晶工坊");
    this.save();
  }

  checkInteract() {
    const t = tileAt(this.map, this.player.x, this.player.y);
    if (this.state === "hub" && t === TILE.PORTAL) {
      this.setHint("按 E 进入熔脉试炼，或点击裂隙", 0.2);
    }
    if (this.state === "hub" && t === TILE.STATION) {
      this.setHint("按 G 打开脉晶工坊", 0.2);
    }
    if (this.state === "dungeon" && t === TILE.EXIT) {
      if (this.floor < 3 && this.exitOpen) {
        this.enterFloor(this.floor + 1);
        this.log(`进入第 ${this.floor} 层`);
      } else if (this.floor < 3) {
        this.setHint("阶梯尚未开启，继续清剿敌人", 0.2);
      }
    }
  }

  interact() {
    const t = tileAt(this.map, this.player.x, this.player.y);
    if (this.state === "hub" && (t === TILE.PORTAL || dist(this.player, this.map.portal) < 1.1)) {
      this.startRun();
    } else if (this.state === "hub" && dist(this.player, this.map.station) < 1.2) {
      this.togglePanel("gem");
    } else if (this.state === "dungeon" && this.floor === 3 && this.bossDead) {
      const chest = this.loot.find((d) => d.kind === "chest");
      if (chest && dist(this.player, chest) < 1.2) this.pickup(chest);
    }
  }

  updateCamera() {
    this.cam.x += (this.player.x - this.cam.x) * 0.12;
    this.cam.y += (this.player.y - this.cam.y) * 0.12;
  }

  clickWorld(button) {
    if (this.state !== "hub" && this.state !== "dungeon") return;
    const w = this.mouse.world;
    if (button === 2) {
      this.player.path = findPath(this.map, this.player.x, this.player.y, w.x, w.y);
      return;
    }
    const drop = this.loot.find((d) => dist(d, w) < 0.55);
    if (drop) {
      this.player.path = findPath(this.map, this.player.x, this.player.y, drop.x, drop.y);
      if (dist(this.player, drop) < 0.9) this.pickup(drop);
      return;
    }
    if (this.state === "hub" && dist(w, this.map.portal) < 0.8) {
      this.player.path = findPath(this.map, this.player.x, this.player.y, this.map.portal.x, this.map.portal.y);
      if (dist(this.player, this.map.portal) < 1.1) this.startRun();
      return;
    }
    const enemy = this.enemies.filter((e) => e.alive).sort((a, b) => dist(a, w) - dist(b, w))[0];
    if (enemy && dist(enemy, w) < 0.8) {
      this.player.facing = angTo(this.player, enemy);
      if (dist(this.player, enemy) <= SKILLS[0].range + enemy.r) this.useSkill(0);
      else this.player.path = findPath(this.map, this.player.x, this.player.y, enemy.x, enemy.y);
      return;
    }
    this.player.path = findPath(this.map, this.player.x, this.player.y, w.x, w.y);
  }

  useSkill(idx) {
    if (this.state !== "hub" && this.state !== "dungeon") return;
    const p = this.player;
    const sk = SKILLS[idx];
    if (p.cds[idx] > 0 || p.attackLock > 0) return;
    if (p.mp < sk.mp) {
      this.setHint("灵息不足");
      return;
    }
    p.mp -= sk.mp;
    p.cds[idx] = sk.cd;
    if (idx === 0) this.doSlash(1, sk.range, false);
    if (idx === 1) this.doSlash(1.55, sk.range, true);
    if (idx === 2) this.doBolt();
    if (idx === 3) this.doDash();
  }

  facingVec() {
    return { x: Math.cos(this.player.facing), y: Math.sin(this.player.facing) };
  }

  doSlash(mul, range, wide) {
    const p = this.player;
    p.attackLock = 0.18;
    this.fx.push({ kind: "slash", x: p.x, y: p.y, facing: p.facing, life: 0.16, wide });
    for (const e of this.enemies) {
      if (!e.alive) continue;
      const d = dist(p, e);
      if (d > range + e.r) continue;
      const a = angTo(p, e);
      let diff = Math.atan2(Math.sin(a - p.facing), Math.cos(a - p.facing));
      if (Math.abs(diff) < (wide ? 1.7 : 0.9) || d < 0.55) {
        this.hurtEnemy(e, p.atk * mul, wide);
      }
    }
  }

  doBolt() {
    const p = this.player;
    const target = this.enemies.filter((e) => e.alive).sort((a, b) => dist(a, p) - dist(b, p))[0];
    if (target && dist(target, p) < 8) p.facing = angTo(p, target);
    const v = this.facingVec();
    this.projectiles.push({
      x: p.x, y: p.y, vx: v.x * 7.5, vy: v.y * 7.5,
      dmg: Math.round(p.atk * 1.35), life: 1.1, from: "player", color: "#ffb15a",
    });
  }

  doDash() {
    const p = this.player;
    p.dashT = 0.16;
    p.iframes = Math.max(p.iframes, 0.2);
    const v = this.facingVec();
    for (let i = 0; i < 8; i++) this.stepActor(p, v.x, v.y, 18, 0.016);
    this.fx.push({ kind: "dash", x: p.x, y: p.y, life: 0.2 });
  }

  usePotion() {
    const p = this.player;
    if (p.potions <= 0) {
      this.setHint("没有药剂了");
      return;
    }
    if (p.hp >= p.maxHp) return;
    p.potions -= 1;
    const heal = Math.round(p.maxHp * 0.4);
    p.hp = Math.min(p.maxHp, p.hp + heal);
    this.floater(p.x, p.y, `+${heal}`, "#8ee09a");
    this.log("饮下回复药剂");
  }

  equipItem(id) {
    const p = this.player;
    const idx = p.inv.findIndex((it) => it.id === id);
    if (idx < 0) return;
    const item = p.inv[idx];
    const prev = p.equip[item.slot];
    p.equip[item.slot] = item;
    p.inv.splice(idx, 1);
    if (prev) p.inv.push(prev);
    this.recomputeStats(false);
    this.log(`装备 ${itemLabel(item)}`);
    this.save();
  }

  unequip(slot) {
    const p = this.player;
    const item = p.equip[slot];
    if (!item) return;
    if (p.inv.length >= 24) {
      this.setHint("背包已满");
      return;
    }
    p.inv.push(item);
    p.equip[slot] = null;
    this.recomputeStats(false);
    this.save();
  }

  fuseSelected() {
    const p = this.player;
    const gem = p.gems.find((g) => g.id === this.selectedGem);
    if (!gem) return "先选择一枚脉晶";
    const same = p.gems.filter((g) => g.type === gem.type && g.rank === gem.rank);
    if (same.length < 3) return "需要三枚同阶同色脉晶";
    if (gem.rank >= 4) return "已是最高阶";
    let removed = 0;
    p.gems = p.gems.filter((g) => {
      if (removed < 3 && g.type === gem.type && g.rank === gem.rank) {
        removed += 1;
        return false;
      }
      return true;
    });
    const next = makeGem(gem.rank + 1, gem.type);
    p.gems.push(next);
    this.selectedGem = next.id;
    this.save();
    return `熔成 ${gemLabel(next)}`;
  }

  socketSelected() {
    const p = this.player;
    const gem = p.gems.find((g) => g.id === this.selectedGem);
    if (!gem) return "先选择一枚脉晶";
    for (const slot of SLOTS) {
      const it = p.equip[slot.id];
      if (!it) continue;
      const hole = it.sockets.findIndex((s) => !s);
      if (hole >= 0) {
        it.sockets[hole] = gem;
        p.gems = p.gems.filter((g) => g.id !== gem.id);
        this.selectedGem = null;
        this.recomputeStats(false);
        this.save();
        return `已镶入 ${itemLabel(it)}`;
      }
    }
    return "已装备物品没有空孔。精良及以上装备才有孔位。";
  }

  togglePanel(name) {
    this.pausedPanel = this.pausedPanel === name ? null : name;
  }

  onDeath() {
    this.state = "dead";
    this.modal = {
      title: "你倒下了",
      body: "余烬尚未熄灭。返回营地重整装备，试炼深度保持不变。",
      action: "camp",
    };
    this.save();
  }

  returnCamp() {
    this.resetRunFields();
    this.placePlayer(this.map.spawn);
    this.recomputeStats(true);
    this.state = "hub";
    this.player.potions = Math.max(this.player.potions, 2);
    this.log("你在营地醒来。");
    this.setHint("休整完毕。走近裂隙按 E 再次进入试炼");
    this.save();
  }

  snapshot() {
    const p = this.player;
    return {
      state: this.state,
      floor: this.floor,
      kills: this.kills,
      killsNeeded: this.killsNeeded,
      exitOpen: this.exitOpen,
      enemies: this.enemies.filter((e) => e.alive).length,
      loot: this.loot.length,
      player: p && {
        x: p.x, y: p.y, hp: p.hp, maxHp: p.maxHp, level: p.level, xp: p.xp,
        gold: p.gold, atk: p.atk, def: p.def, inv: p.inv.length, potions: p.potions,
        gems: p.gems.length, runDepth: p.runDepth, clears: p.clears,
        weapon: p.equip.weapon ? itemLabel(p.equip.weapon) : null,
      },
    };
  }
}

export { SAVE_KEY };
