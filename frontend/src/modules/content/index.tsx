import { FileText, Image } from 'lucide-react';

import type { FrontModule } from '@/platform/lib/module';

import { AdminPostsPage, AdminMediaPage } from '@/modules/content/pages/lazy';

export const content: FrontModule = {
  name: 'content',
  routes: [
    { path: '/admin/posts', element: <AdminPostsPage />, guard: 'admin' },
    { path: '/admin/media', element: <AdminMediaPage />, guard: 'admin' },
  ],
  adminCards: [
    {
      to: '/admin/posts',
      title: 'Posts',
      description: 'Blog posts for the public site: create, edit, publish.',
      icon: FileText,
    },
    {
      to: '/admin/media',
      title: 'Media',
      description: 'Images uploaded from the post editor.',
      icon: Image,
    },
  ],
};
