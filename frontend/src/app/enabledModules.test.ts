import { describe, expect, it } from 'vitest';

import { enabledModules } from './enabledModules';

const modules = [{ name: 'content' }, { name: 'billing' }];

describe('enabledModules', () => {
  it('leaves out a switched-off module', () => {
    expect(enabledModules(modules, ['billing'])).toEqual([{ name: 'content' }]);
  });

  it('keeps every module when the API could not be asked', () => {
    expect(enabledModules(modules, undefined)).toEqual(modules);
  });
});
