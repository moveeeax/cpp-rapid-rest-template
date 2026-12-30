/**
 * What a module can add to the shell. Each module exports one FrontModule from
 * its index.tsx and app/modules.ts lists them; removing a module is deleting its
 * directory and that line. Core pages reach the list through useModules(), so
 * they never import a module. It holds the modules the API has switched on.
 */
import { createContext, useContext, type ComponentType, type ReactElement } from 'react';

type Icon = ComponentType<{ className?: string }>;

export type RouteGuard = 'public' | 'auth' | 'confirmed' | 'admin';

export interface RouteEntry {
  path: string;
  element: ReactElement;
  guard: RouteGuard;
  /** When present, the route shows up in the top nav with this label. */
  navLabel?: string;
  navIcon?: Icon;
  /** Extra permission bit a non-admin route must carry (rare). */
  requirePermission?: number;
}

export interface FrontModule {
  /** The backend feature's name (Module.cpp): a switched-off one is hidden. */
  name: string;
  routes: RouteEntry[];
  /** Tiles on the admin dashboard. */
  adminCards?: { to: string; title: string; description: string; icon: Icon }[];
  /** Shown next to the signed-in user's name in the navigation. */
  AccountLink?: ComponentType<{ mobile?: boolean; onClick?: () => void }>;
  /** A card on the admin page of one user. */
  UserSection?: ComponentType<{ user: { id: string; email: string } }>;
}

export const ModulesContext = createContext<FrontModule[]>([]);

export function useModules(): FrontModule[] {
  return useContext(ModulesContext);
}
