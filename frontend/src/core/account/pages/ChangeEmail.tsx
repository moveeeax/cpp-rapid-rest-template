import { useForm } from 'react-hook-form';
import { zodResolver } from '@hookform/resolvers/zod';
import type { z } from 'zod';

import { Alert, AlertDescription } from '@/platform/components/ui/alert';
import { Button } from '@/platform/components/ui/button';
import { FormField } from '@/platform/components/FormField';
import {
  Card,
  CardContent,
  CardDescription,
  CardHeader,
  CardTitle,
} from '@/platform/components/ui/card';
import { useApiMutation } from '@/platform/hooks/useApiMutation';
import { useErrorToast } from '@/platform/hooks/useErrorToast';
import { api } from '@/platform/lib/api/client';
import { changeEmailSchema } from '@/core/users/lib/schemas/auth';

type FormValues = z.infer<typeof changeEmailSchema>;

export function ChangeEmailPage() {
  const {
    register,
    handleSubmit,
    formState: { errors, isSubmitting },
  } = useForm<FormValues>({ resolver: zodResolver(changeEmailSchema) });

  const change = useApiMutation((values: FormValues) =>
    api.postJson('/api/v1/account/change-email-request', { body: values }),
  );
  useErrorToast(change.error);

  const onSubmit = handleSubmit((values) => change.mutate(values));

  return (
    <div className="container mx-auto max-w-md py-8">
      <Card>
        <CardHeader>
          <CardTitle>Change your email</CardTitle>
          <CardDescription>
            We'll send a confirmation link to the new address. Your current email stays active until
            you click it.
          </CardDescription>
        </CardHeader>
        <CardContent>
          {change.isSuccess ? (
            <Alert variant="success">
              <AlertDescription>
                Confirmation email queued. Check the new address for a link.
              </AlertDescription>
            </Alert>
          ) : (
            <form className="space-y-4" onSubmit={onSubmit}>
              <FormField
                id="new_email"
                type="email"
                label="New email"
                error={errors.new_email?.message}
                {...register('new_email')}
              />
              <FormField
                id="password"
                type="password"
                label="Confirm with current password"
                error={errors.password?.message}
                {...register('password')}
              />
              <Button type="submit" className="w-full" disabled={isSubmitting || change.isPending}>
                Send confirmation link
              </Button>
            </form>
          )}
        </CardContent>
      </Card>
    </div>
  );
}
