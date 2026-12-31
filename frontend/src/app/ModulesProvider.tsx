import type { ReactNode } from 'react';
import { useQuery } from '@tanstack/react-query';

import { enabledModules } from './enabledModules';
import { api } from '@/platform/lib/api/client';
import { ModulesContext, type FrontModule } from '@/platform/lib/module';

/**
 * Provides the modules the API has switched on. Nothing renders until the
 * answer is in, so a hidden page never flashes and a deep link to a live one is
 * not taken for a 404. If the request fails every module stays: the API still
 * refuses the switched-off ones.
 */
export function ModulesProvider({
  modules,
  children,
}: {
  modules: FrontModule[];
  children: ReactNode;
}) {
  const features = useQuery({
    queryKey: ['features'],
    queryFn: () => api.getJson('/api/v1/features'),
    staleTime: Infinity,
    gcTime: Infinity,
  });

  if (features.isPending) {
    return <div className="container mx-auto py-8 text-muted-foreground">Loading…</div>;
  }
  const enabled = enabledModules(modules, features.data?.data.disabled);
  return <ModulesContext.Provider value={enabled}>{children}</ModulesContext.Provider>;
}
