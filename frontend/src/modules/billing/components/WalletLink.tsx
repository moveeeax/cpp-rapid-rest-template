import { useQuery } from '@tanstack/react-query';
import { Link } from 'react-router-dom';
import { Wallet } from 'lucide-react';

import { api } from '@/platform/lib/api/client';
import { cn } from '@/platform/lib/utils';
import { billingKeys } from '@/modules/billing/lib/queryKeys';

/**
 * The wallet balance next to the user's name, and the only entry point to
 * /billing. With billing disabled the request 404s and nothing is rendered.
 */
export function WalletLink({ mobile, onClick }: { mobile?: boolean; onClick?: () => void }) {
  const walletQ = useQuery({
    queryKey: billingKeys.wallet(),
    queryFn: () => api.getJson('/api/v1/billing/wallet', { query: { limit: 1 } }),
  });
  if (!walletQ.isSuccess) return null;
  return (
    <Link
      to="/billing"
      aria-label="Wallet balance"
      onClick={onClick}
      className={cn(
        'flex items-center rounded text-muted-foreground focus-visible:outline-none focus-visible:ring-2 focus-visible:ring-ring',
        mobile
          ? 'gap-2 px-2 py-2 hover:bg-accent'
          : 'gap-1 hover:text-foreground focus-visible:ring-offset-2 focus-visible:ring-offset-background',
      )}
    >
      <Wallet className={mobile ? 'h-4 w-4' : 'h-3.5 w-3.5'} />
      {walletQ.data.data.balance.toLocaleString()}
      {mobile && ' credits'}
    </Link>
  );
}
