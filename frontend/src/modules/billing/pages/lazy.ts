// Admin pages are code-split so that signed-out visitors do not download them.
import { lazy } from 'react';

export const AdminBillingPage = lazy(() =>
  import('@/modules/billing/pages/admin/Billing').then((m) => ({ default: m.AdminBillingPage })),
);
