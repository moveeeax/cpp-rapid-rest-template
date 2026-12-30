// Admin pages are code-split so that signed-out visitors do not download them.
import { lazy } from 'react';

export const AdminPostsPage = lazy(() =>
  import('@/modules/content/pages/Posts').then((m) => ({ default: m.AdminPostsPage })),
);
export const AdminMediaPage = lazy(() =>
  import('@/modules/content/pages/Media').then((m) => ({ default: m.AdminMediaPage })),
);
