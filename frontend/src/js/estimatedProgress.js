const STORAGE_PREFIX = 'mcm-progress-duration:';
const UPDATE_INTERVAL_MS = 200;
/* never show more than this share of a step before the step really finished */
const MAX_SHARE = 0.95;

/** Run a step that reports no progress and move a progress value smoothly while it runs.
 *
 * The progress moves linearly from `from` towards `to` over the expected duration, which is the
 * duration of the last successful run of the same step (stored in the browser) or `defaultMs`.
 * It stops just before `to` until the step finished.
 *
 * @param {import('vue').Ref<number>} progress - Progress value [%] to update.
 * @param {number} from - Progress value at the start of the step [%].
 * @param {number} to - Progress value at the end of the step [%].
 * @param {string} key - Name of the step, used to remember its duration.
 * @param {number} defaultMs - Expected duration when the step has not run before [ms].
 * @param {() => Promise<any>} stepFn - Function running the step.
 * @returns {Promise<any>} Resolves with the result of stepFn.
 */
export async function withEstimatedProgress (progress, from, to, key, defaultMs, stepFn) {
  let expectedMs = defaultMs;
  try {
    const stored = Number(window.localStorage.getItem(STORAGE_PREFIX + key));
    if (stored > 0) {
      expectedMs = stored;
    }
  } catch {
    // storage not available, use the default
  }

  const start = Date.now();
  progress.value = from;
  const timer = setInterval(() => {
    const share = Math.min((Date.now() - start) / expectedMs, 1) * MAX_SHARE;
    progress.value = Math.max(progress.value, Math.round(from + ((to - from) * share)));
  }, UPDATE_INTERVAL_MS);

  try {
    const result = await stepFn();
    try {
      window.localStorage.setItem(STORAGE_PREFIX + key, String(Date.now() - start));
    } catch {
      // storage not available, nothing to remember
    }
    progress.value = to;
    return result;
  } finally {
    clearInterval(timer);
  }
}
