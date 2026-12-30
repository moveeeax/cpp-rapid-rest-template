export const billingKeys = {
  packages: () => ['billing', 'packages'] as const,
  /** Own wallet balance + ledger page. usePagedQuery-style: page appended by callers. */
  wallet: (page?: number) =>
    page === undefined ? (['billing', 'wallet'] as const) : (['billing', 'wallet', page] as const),
  admin: {
    packages: () => ['admin', 'billing', 'packages'] as const,
    /**
     * Payments list. `filter` is the serialised status filter — a changed
     * filter is a fresh cache entry; the bare prefix still matches every
     * variant for invalidation. usePagedQuery appends the page number.
     */
    payments: (filter?: string, page?: number) => {
      if (filter === undefined) return ['admin', 'billing', 'payments'] as const;
      if (page === undefined) return ['admin', 'billing', 'payments', filter] as const;
      return ['admin', 'billing', 'payments', filter, page] as const;
    },
    settings: () => ['admin', 'billing', 'settings'] as const,
    /**
     * Metrics snapshot for a fork-built dashboard (see the extension-point
     * note in modules/billing/pages/admin/Billing.tsx). Keyed by period so switching a
     * day/week/month toggle is a fresh cache entry (and a refetch).
     */
    metrics: (period: 'day' | 'week' | 'month') => ['admin', 'billing', 'metrics', period] as const,
  },
};
