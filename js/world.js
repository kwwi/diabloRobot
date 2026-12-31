export const TILE = { WALL: 1, FLOOR: 0, EXIT: 2, PORTAL: 3, STATION: 4 };

function inBounds(map, x, y) {
  return x >= 0 && y >= 0 && x < map.w && y < map.h;
}

export function isWalkable(map, x, y) {
  const tx = Math.floor(x);
  const ty = Math.floor(y);
  if (!inBounds(map, tx, ty)) return false;
  return map.tiles[ty][tx] !== TILE.WALL;
}

export function canStand(map, x, y, radius) {
  const pts = [
    [x, y],
    [x + radius, y],
    [x - radius, y],
    [x, y + radius],
    [x, y - radius],
  ];
  return pts.every(([px, py]) => isWalkable(map, px, py));
}

function carveRoom(map, room) {
  for (let y = room.y; y < room.y + room.h; y++) {
    for (let x = room.x; x < room.x + room.w; x++) {
      map.tiles[y][x] = TILE.FLOOR;
    }
  }
}

function carveCorridor(map, a, b) {
  let x = Math.floor(a.x);
  let y = Math.floor(a.y);
  const tx = Math.floor(b.x);
  const ty = Math.floor(b.y);
  while (x !== tx) {
    map.tiles[y][x] = TILE.FLOOR;
    if (y + 1 < map.h) map.tiles[y + 1][x] = TILE.FLOOR;
    x += x < tx ? 1 : -1;
  }
  while (y !== ty) {
    map.tiles[y][x] = TILE.FLOOR;
    if (x + 1 < map.w) map.tiles[y][x + 1] = TILE.FLOOR;
    y += y < ty ? 1 : -1;
  }
}

function overlaps(a, b) {
  return !(a.x + a.w + 1 < b.x || b.x + b.w + 1 < a.x || a.y + a.h + 1 < b.y || b.y + b.h + 1 < a.y);
}

function roomCenter(room) {
  return { x: room.x + Math.floor(room.w / 2) + 0.5, y: room.y + Math.floor(room.h / 2) + 0.5 };
}

export function makeHub() {
  const w = 22;
  const h = 18;
  const tiles = Array.from({ length: h }, (_, y) =>
    Array.from({ length: w }, (_, x) => (x === 0 || y === 0 || x === w - 1 || y === h - 1 ? TILE.WALL : TILE.FLOOR))
  );
  tiles[3][11] = TILE.PORTAL;
  tiles[8][4] = TILE.STATION;
  return {
    kind: "hub",
    w,
    h,
    tiles,
    spawn: { x: 11.5, y: 12.5 },
    portal: { x: 11.5, y: 3.5 },
    station: { x: 4.5, y: 8.5 },
    rooms: [],
  };
}

export function makeDungeon(floor, depth) {
  const w = 40;
  const h = 40;
  const tiles = Array.from({ length: h }, () => Array(w).fill(TILE.WALL));
  const map = { kind: "dungeon", floor, depth, w, h, tiles, rooms: [] };
  let tries = 0;
  while (map.rooms.length < 7 && tries < 80) {
    tries += 1;
    const rw = 5 + Math.floor(Math.random() * 5);
    const rh = 5 + Math.floor(Math.random() * 5);
    const rx = 2 + Math.floor(Math.random() * (w - rw - 4));
    const ry = 2 + Math.floor(Math.random() * (h - rh - 4));
    const room = { x: rx, y: ry, w: rw, h: rh };
    if (map.rooms.some((r) => overlaps(r, room))) continue;
    carveRoom(map, room);
    if (map.rooms.length) {
      carveCorridor(map, roomCenter(map.rooms[map.rooms.length - 1]), roomCenter(room));
    }
    map.rooms.push(room);
  }
  if (map.rooms.length < 2) return makeDungeon(floor, depth);
  const start = roomCenter(map.rooms[0]);
  const last = roomCenter(map.rooms[map.rooms.length - 1]);
  map.spawn = start;
  map.exit = last;
  map.tiles[Math.floor(last.y)][Math.floor(last.x)] = TILE.EXIT;
  return map;
}

export function findPath(map, sx, sy, tx, ty) {
  const start = { x: Math.floor(sx), y: Math.floor(sy) };
  const goal = { x: Math.floor(tx), y: Math.floor(ty) };
  if (!inBounds(map, start.x, start.y) || !inBounds(map, goal.x, goal.y)) return [];
  const key = (x, y) => `${x},${y}`;
  const q = [start];
  const came = new Map();
  came.set(key(start.x, start.y), null);
  const dirs = [[1, 0], [-1, 0], [0, 1], [0, -1], [1, 1], [1, -1], [-1, 1], [-1, -1]];
  while (q.length) {
    const cur = q.shift();
    if (cur.x === goal.x && cur.y === goal.y) break;
    for (const [dx, dy] of dirs) {
      const nx = cur.x + dx;
      const ny = cur.y + dy;
      if (!inBounds(map, nx, ny) || map.tiles[ny][nx] === TILE.WALL) continue;
      if (dx && dy && (map.tiles[cur.y][nx] === TILE.WALL || map.tiles[ny][cur.x] === TILE.WALL)) continue;
      const k = key(nx, ny);
      if (came.has(k)) continue;
      came.set(k, cur);
      q.push({ x: nx, y: ny });
    }
  }
  if (!came.has(key(goal.x, goal.y))) return [];
  const path = [];
  let cur = goal;
  while (cur) {
    path.push({ x: cur.x + 0.5, y: cur.y + 0.5 });
    cur = came.get(key(cur.x, cur.y));
  }
  path.reverse();
  return path;
}

export function tileAt(map, x, y) {
  const tx = Math.floor(x);
  const ty = Math.floor(y);
  if (!inBounds(map, tx, ty)) return TILE.WALL;
  return map.tiles[ty][tx];
}
