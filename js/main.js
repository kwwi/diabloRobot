import { Game } from "./game.js";
import { render, screenToWorld } from "./render.js";
import { bindUi, syncUi } from "./ui.js";

const canvas = document.getElementById("game");
const ctx = canvas.getContext("2d");
const game = new Game();

function resize() {
  const w = canvas.clientWidth;
  const h = canvas.clientHeight;
  if (canvas.width !== w || canvas.height !== h) {
    canvas.width = w;
    canvas.height = h;
  }
}

function canvasPoint(ev) {
  const r = canvas.getBoundingClientRect();
  const sx = ((ev.clientX - r.left) / r.width) * canvas.width;
  const sy = ((ev.clientY - r.top) / r.height) * canvas.height;
  return { sx, sy };
}

bindUi(game, {
  newGame() {
    game.newGame();
    game.recomputeStats(true);
  },
  continueGame() {
    game.loadGame();
  },
  modalOk() {
    const action = game.modal?.action;
    game.modal = null;
    if (action === "finish") game.finishRun();
    if (action === "camp") game.returnCamp();
  },
});

window.addEventListener("keydown", (ev) => {
  const k = ev.key.toLowerCase();
  game.keys.add(k);
  if (["arrowup", "arrowdown", "arrowleft", "arrowright", " "].includes(k) || ["1", "2", "3", "4"].includes(k)) {
    ev.preventDefault();
  }
  if (game.state === "title") return;
  if (k === "i") game.togglePanel("inv");
  if (k === "c") game.togglePanel("char");
  if (k === "g") game.togglePanel("gem");
  if (k === "e") game.interact();
  if (k === "q") game.usePotion();
  if (k === "1") game.useSkill(0);
  if (k === "2") game.useSkill(1);
  if (k === "3") game.useSkill(2);
  if (k === "4") game.useSkill(3);
  if (k === "escape") game.pausedPanel = null;
});
window.addEventListener("keyup", (ev) => game.keys.delete(ev.key.toLowerCase()));

canvas.addEventListener("contextmenu", (ev) => ev.preventDefault());
canvas.addEventListener("mousemove", (ev) => {
  const { sx, sy } = canvasPoint(ev);
  game.mouse.x = sx;
  game.mouse.y = sy;
  game.mouse.world = screenToWorld(sx, sy, game.cam, canvas);
});
canvas.addEventListener("mousedown", (ev) => {
  if (game.state === "title") return;
  const { sx, sy } = canvasPoint(ev);
  game.mouse.world = screenToWorld(sx, sy, game.cam, canvas);
  game.clickWorld(ev.button);
});

window.__JINMAI__ = {
  game,
  snapshot: () => game.snapshot(),
  startNew() {
    game.newGame();
    game.recomputeStats(true);
  },
  enterRun() { game.startRun(); },
  skill(i) { game.useSkill(i); },
  potion() { game.usePotion(); },
  interact() { game.interact(); },
  giveXp(n) { game.gainXp(n); },
  giveItem(item) { game.player.inv.push(item); },
  giveGem(gem) { game.player.gems.push(gem); },
};

let last = performance.now();
function frame(now) {
  const dt = Math.min(0.05, (now - last) / 1000);
  last = now;
  resize();
  game.update(dt);
  render(ctx, game, canvas);
  syncUi(game);
  requestAnimationFrame(frame);
}
requestAnimationFrame(frame);
