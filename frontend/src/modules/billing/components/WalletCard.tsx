import { useState } from 'react';

import { Button } from '@/platform/components/ui/button';
import { Card, CardContent, CardHeader, CardTitle } from '@/platform/components/ui/card';
import { AdjustDialog } from '@/modules/billing/components/AdjustDialog';

export function WalletCard({ user }: { user: { id: string; email: string } }) {
  const [adjusting, setAdjusting] = useState(false);
  return (
    <>
      <Card>
        <CardHeader>
          <CardTitle>Wallet</CardTitle>
        </CardHeader>
        <CardContent className="space-y-2">
          <p className="text-sm text-muted-foreground">
            Manually credit or debit this user&apos;s wallet. The reason is recorded in the audit
            log; optionally email the user.
          </p>
          <Button variant="outline" onClick={() => setAdjusting(true)}>
            Adjust balance
          </Button>
        </CardContent>
      </Card>
      {adjusting && (
        <AdjustDialog
          initialUserId={user.id}
          userLabel={user.email}
          onClose={() => setAdjusting(false)}
        />
      )}
    </>
  );
}
