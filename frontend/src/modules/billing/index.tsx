import { Wallet } from 'lucide-react';

import type { FrontModule } from '@/platform/lib/module';
import { WalletCard } from '@/modules/billing/components/WalletCard';
import { WalletLink } from '@/modules/billing/components/WalletLink';
import { BillingPage } from '@/modules/billing/pages/Billing';
import { BillingCancelPage } from '@/modules/billing/pages/BillingCancel';
import { BillingReturnPage } from '@/modules/billing/pages/BillingReturn';

import { AdminBillingPage } from '@/modules/billing/pages/lazy';

export const billing: FrontModule = {
  name: 'billing',
  routes: [
    // No nav label: WalletLink is the entry point. /return and /cancel are
    // PayPal's redirect targets (billing.paypal.*_url, docs/CONFIG.md).
    { path: '/billing', element: <BillingPage />, guard: 'confirmed' },
    { path: '/billing/return', element: <BillingReturnPage />, guard: 'confirmed' },
    { path: '/billing/cancel', element: <BillingCancelPage />, guard: 'confirmed' },
    { path: '/admin/billing', element: <AdminBillingPage />, guard: 'admin' },
  ],
  adminCards: [
    {
      to: '/admin/billing',
      title: 'Billing',
      description: 'Packages, rate/bounds, payments and wallet adjustments.',
      icon: Wallet,
    },
  ],
  AccountLink: WalletLink,
  UserSection: WalletCard,
};
