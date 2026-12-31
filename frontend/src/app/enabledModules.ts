/**
 * The modules the API has not switched off. `disabled` is undefined when the
 * API could not be asked: every module stays, and the API still refuses the
 * switched-off ones.
 */
export function enabledModules<M extends { name: string }>(
  modules: M[],
  disabled: string[] | undefined,
): M[] {
  return modules.filter((m) => !disabled?.includes(m.name));
}
