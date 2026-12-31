import { QUALITY, GEMS } from "./data.js";
import { TILE } from "./world.js";

const TILE_W = 64;
const TILE_H = 32;

export function worldToScreen(x, y, cam, canvas) {
  return {
    x: (x - y - (cam.x - cam.y)) * (TILE_W / 2) + canvas.width / 2,
    y: (x + y - (cam.x + cam.y)) * (TILE_H / 2) + canvas.height / 2 + 20,
  };
}

export function screenToWorld(sx, sy, cam, canvas) {
  const rx = sx - canvas.width / 2;
  const ry = sy - canvas.height / 2 - 20;
  const a = rx / (TILE_W / 2);
  const b = ry / (TILE_H / 2);
  return {
    x: (a + b) / 2 + cam.x,
    y: (b - a) / 2 + cam.y,
  };
}

function diamond(ctx, x, y, fill, stroke) {
  ctx.beginPath();
  ctx.moveTo(x, y - TILE_H / 2);
  ctx.lineTo(x + TILE_W / 2, y);
  ctx.lineTo(x, y + TILE_H / 2);
  ctx.lineTo(x - TILE_W / 2, y);
  ctx.closePath();
  ctx.fillStyle = fill;
  ctx.fill();
  if (stroke) {
    ctx.strokeStyle = stroke;
    ctx.lineWidth = 1;
    ctx.stroke();
  }
}

function drawActor(ctx, sx, sy, color, radiusPx, hurt) {
  ctx.fillStyle = "rgba(0,0,0,0.28)";
  ctx.beginPath();
  ctx.ellipse(sx, sy + 8, radiusPx * 0.9, radiusPx * 0.4, 0, 0, Math.PI * 2);
  ctx.fill();
  ctx.fillStyle = hurt ? "#fff4d8" : color;
  ctx.beginPath();
  ctx.ellipse(sx, sy - 6, radiusPx * 0.7, radiusPx * 1.05, 0, 0, Math.PI * 2);
  ctx.fill();
  ctx.fillStyle = "#1a120c";
  ctx.beginPath();
  ctx.arc(sx, sy - 16, radiusPx * 0.38, 0, Math.PI * 2);
  ctx.fill();
}

export function render(ctx, game, canvas) {
  const { width, height } = canvas;
  ctx.clearRect(0, 0, width, height);
  const g = ctx.createLinearGradient(0, 0, 0, height);
  g.addColorStop(0, "#101820");
  g.addColorStop(1, "#0a0e12");
  ctx.fillStyle = g;
  ctx.fillRect(0, 0, width, height);

  if (!game.map || !game.player) return;

  const shakeX = game.shake ? (Math.random() - 0.5) * 8 * game.shake : 0;
  const shakeY = game.shake ? (Math.random() - 0.5) * 8 * game.shake : 0;
  ctx.save();
  ctx.translate(shakeX, shakeY);

  const map = game.map;
  const cam = game.cam;
  const minX = Math.max(0, Math.floor(cam.x - 18));
  const maxX = Math.min(map.w - 1, Math.ceil(cam.x + 18));
  const minY = Math.max(0, Math.floor(cam.y - 18));
  const maxY = Math.min(map.h - 1, Math.ceil(cam.y + 18));

  const tiles = [];
  for (let y = minY; y <= maxY; y++) {
    for (let x = minX; x <= maxX; x++) tiles.push({ x, y, t: map.tiles[y][x] });
  }
  tiles.sort((a, b) => a.x + a.y - (b.x + b.y));

  const nearFloor = (x, y) => {
    for (let oy = -1; oy <= 1; oy++) {
      for (let ox = -1; ox <= 1; ox++) {
        const nx = x + ox;
        const ny = y + oy;
        if (nx < 0 || ny < 0 || nx >= map.w || ny >= map.h) continue;
        if (map.tiles[ny][nx] !== TILE.WALL) return true;
      }
    }
    return false;
  };

  for (const tile of tiles) {
    const p = worldToScreen(tile.x + 0.5, tile.y + 0.5, cam, canvas);
    if (tile.t === TILE.WALL) {
      if (!nearFloor(tile.x, tile.y)) continue;
      diamond(ctx, p.x, p.y + 8, "#151b22", "#0d1218");
      diamond(ctx, p.x, p.y - 14, "#31404c", "#1c2730");
    } else {
      const hub = map.kind === "hub";
      const fill = hub ? "#3a4034" : ((tile.x + tile.y) % 2 === 0 ? "#3a3128" : "#332b24");
      diamond(ctx, p.x, p.y, fill, "#241e18");
      if (tile.t === TILE.PORTAL) {
        ctx.fillStyle = "rgba(78,198,181,0.85)";
        ctx.beginPath();
        ctx.ellipse(p.x, p.y - 8, 12, 18, 0, 0, Math.PI * 2);
        ctx.fill();
      } else if (tile.t === TILE.STATION) {
        ctx.fillStyle = "#4ec6b5";
        ctx.fillRect(p.x - 8, p.y - 18, 16, 14);
      } else if (tile.t === TILE.EXIT) {
        ctx.fillStyle = game.exitOpen ? "#f0c27a" : "#5a4a32";
        ctx.beginPath();
        ctx.moveTo(p.x, p.y - 16);
        ctx.lineTo(p.x + 10, p.y);
        ctx.lineTo(p.x - 10, p.y);
        ctx.fill();
      }
    }
  }

  const sprites = [];
  for (const drop of game.loot) {
    sprites.push({ z: drop.x + drop.y, kind: "loot", drop });
  }
  for (const e of game.enemies) {
    if (e.alive) sprites.push({ z: e.x + e.y, kind: "enemy", e });
  }
  sprites.push({ z: game.player.x + game.player.y, kind: "player" });
  sprites.sort((a, b) => a.z - b.z);

  for (const s of sprites) {
    if (s.kind === "loot") drawLoot(ctx, s.drop, cam, canvas);
    if (s.kind === "enemy") drawEnemy(ctx, s.e, cam, canvas);
    if (s.kind === "player") drawPlayer(ctx, game.player, cam, canvas);
  }

  for (const b of game.projectiles) {
    const p = worldToScreen(b.x, b.y, cam, canvas);
    ctx.fillStyle = b.color;
    ctx.beginPath();
    ctx.arc(p.x, p.y - 8, 5, 0, Math.PI * 2);
    ctx.fill();
  }

  for (const f of game.fx) {
    if (f.kind === "slash") {
      const p = worldToScreen(f.x, f.y, cam, canvas);
      ctx.strokeStyle = f.wide ? "rgba(255,200,120,0.9)" : "rgba(255,240,210,0.85)";
      ctx.lineWidth = f.wide ? 4 : 3;
      ctx.beginPath();
      ctx.arc(p.x, p.y - 8, f.wide ? 28 : 22, f.facing - 0.8, f.facing + 0.8);
      ctx.stroke();
    }
    if (f.kind === "ring") {
      const p = worldToScreen(f.x, f.y, cam, canvas);
      ctx.strokeStyle = "rgba(255,120,60,0.8)";
      ctx.lineWidth = 3;
      ctx.beginPath();
      ctx.ellipse(p.x, p.y, f.r * 32, f.r * 16, 0, 0, Math.PI * 2);
      ctx.stroke();
    }
  }

  for (const f of game.floaters) {
    const p = worldToScreen(f.x, f.y, cam, canvas);
    ctx.globalAlpha = Math.max(0, f.life / 0.9);
    ctx.fillStyle = f.color;
    ctx.font = "bold 14px sans-serif";
    ctx.textAlign = "center";
    ctx.fillText(f.text, p.x, p.y - 28);
    ctx.globalAlpha = 1;
  }

  ctx.restore();
}

function drawPlayer(ctx, player, cam, canvas) {
  const p = worldToScreen(player.x, player.y, cam, canvas);
  drawActor(ctx, p.x, p.y, "#d4894c", 16, player.iframes > 0);
  ctx.strokeStyle = "#f0c27a";
  ctx.lineWidth = 2;
  ctx.beginPath();
  ctx.moveTo(p.x, p.y - 8);
  ctx.lineTo(p.x + Math.cos(player.facing) * 16, p.y - 8 + Math.sin(player.facing) * 8);
  ctx.stroke();
}

function drawEnemy(ctx, e, cam, canvas) {
  const p = worldToScreen(e.x, e.y, cam, canvas);
  drawActor(ctx, p.x, p.y, e.color, e.boss ? 26 : e.elite ? 20 : 15, e.hurt > 0);
  const w = e.boss ? 46 : 28;
  ctx.fillStyle = "#1a1010";
  ctx.fillRect(p.x - w / 2, p.y - (e.boss ? 42 : 32), w, 4);
  ctx.fillStyle = e.boss ? "#ff7a3a" : "#c44b4b";
  ctx.fillRect(p.x - w / 2, p.y - (e.boss ? 42 : 32), w * (e.hp / e.maxHp), 4);
  if (e.boss || e.elite) {
    ctx.fillStyle = "#f0c27a";
    ctx.font = "11px sans-serif";
    ctx.textAlign = "center";
    ctx.fillText(e.name, p.x, p.y - (e.boss ? 48 : 38));
  }
}

function drawLoot(ctx, drop, cam, canvas) {
  const p = worldToScreen(drop.x, drop.y, cam, canvas);
  if (drop.kind === "item") {
    const c = QUALITY[drop.item.quality].color;
    ctx.fillStyle = c;
    ctx.beginPath();
    ctx.moveTo(p.x, p.y - 16);
    ctx.lineTo(p.x + 7, p.y - 6);
    ctx.lineTo(p.x, p.y);
    ctx.lineTo(p.x - 7, p.y - 6);
    ctx.fill();
    ctx.fillStyle = c;
    ctx.font = "11px sans-serif";
    ctx.textAlign = "center";
    ctx.fillText(drop.item.name, p.x, p.y - 20);
  } else if (drop.kind === "gem") {
    ctx.fillStyle = GEMS[drop.gem.type].color;
    ctx.beginPath();
    ctx.arc(p.x, p.y - 8, 6, 0, Math.PI * 2);
    ctx.fill();
  } else if (drop.kind === "potion") {
    ctx.fillStyle = "#c44b4b";
    ctx.fillRect(p.x - 4, p.y - 14, 8, 12);
  } else if (drop.kind === "chest") {
    ctx.fillStyle = "#d4894c";
    ctx.fillRect(p.x - 12, p.y - 16, 24, 16);
    ctx.fillStyle = "#f0c27a";
    ctx.fillRect(p.x - 12, p.y - 10, 24, 3);
  }
}
