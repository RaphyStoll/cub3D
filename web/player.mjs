import createCub3D from './cub3d.mjs';

/** What the game understands, as X11 names its keys. */
export const KEYS = {
  left: 65361, up: 65362, right: 65363, down: 65364,
  escape: 65307, tab: 65289, enter: 65293, space: 32, sprint: 65505,
  forward: 119, strafeLeft: 97, back: 115, strafeRight: 100, door: 101, map: 109, smooth: 107, smoothing: 108,
};

/** Emscripten throws this to unwind the stack when the game exits. */
const quietly = (call) => {
  try {
    call();
  } catch (error) {
    if (error?.name !== 'ExitStatus') throw error;
  }
};

const nextToThisFile = (file) => new URL(file, import.meta.url).href;

const download = async (address) => {
  const response = await fetch(address);

  if (!response.ok) throw new Error(`${address}: ${response.status}`);
  return response;
};

/**
 * Loads the game on a canvas and starts it. The page decides which of its keys go to the game.
 * `locate` gives the address of a file of the build, for a page that renames them.
 * `onWin` runs each time the player collects everything and reaches the way out of a map.
 * `onSecretEnd` runs each time the player reaches the hidden ending.
 * `onEnd` runs once, whether the player quits or the page calls `stop`.
 */
export async function startCub3D({ canvas, maps, onEnd, onWin, onSecretEnd, onAbort, locate = nextToThisFile }) {
  let ended = false;
  // Left to fetch its files itself, Emscripten waits for ever when that fails.
  const files = await (await download(locate('cub3d.data'))).arrayBuffer();
  const options = {
    canvas,
    onWin,
    onSecretEnd,
    arguments: maps ?? (await (await download(locate('maps.json'))).json()),
    getPreloadedPackage: () => files,
    locateFile: (file) => locate(file),
    onExit: () => {
      if (ended) return;
      ended = true;
      onEnd?.();
    },
    onAbort: (reason) => {
      ended = true;
      options.closeSound?.();
      onAbort?.(reason);
    },
  };
  const game = await createCub3D(options);
  const unlessEnded = (call) => {
    if (!ended) quietly(call);
  };

  return {
    key: (name, isDown) => unlessEnded(() => game._web_key(KEYS[name], isDown ? 1 : 0)),
    /** Turns the view, by a distance of the mouse in pixels: positive to the right. */
    look: (distance) => unlessEnded(() => game._web_look(Math.round(distance))),
    pause: () => unlessEnded(() => game._web_pause(1)),
    resume: () => unlessEnded(() => game._web_pause(0)),
    /** From 1 to 100 percent of the normal speed. */
    speed: (percent) => unlessEnded(() => game._web_speed(percent)),
    /** The game starts silent: the page turns the sound on when the player asks for it. */
    sound: (on) => unlessEnded(() => game._web_sound(on ? 1 : 0)),
    stop: () => unlessEnded(() => game._web_stop()),
  };
}
