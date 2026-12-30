import { lazy } from 'react';
import { Shield, ScrollText } from 'lucide-react';

import { Permission } from '@/core/users/lib/permissions';
import { useModules, type RouteEntry, type RouteGuard } from '@/platform/lib/module';

import { HomePage } from '@/app/pages/Home';
import { AboutPage } from '@/app/pages/About';
import { LoginPage } from '@/core/auth/pages/Login';
import { RegisterPage } from '@/core/auth/pages/Register';
import { CheckEmailPage } from '@/core/auth/pages/CheckEmail';
import { ConfirmEmailPage } from '@/core/auth/pages/ConfirmEmail';
import { ConfirmChangeEmailPage } from '@/core/account/pages/ConfirmChangeEmail';
import { UnconfirmedPage } from '@/core/auth/pages/Unconfirmed';
import { ProfilePage } from '@/core/account/pages/Profile';
import { ChangePasswordPage } from '@/core/account/pages/ChangePassword';
import { ChangeEmailPage } from '@/core/account/pages/ChangeEmail';
import { RequestResetPage } from '@/core/auth/pages/RequestReset';
import { ResetPasswordPage } from '@/core/auth/pages/ResetPassword';
import { JoinFromInvitePage } from '@/core/auth/pages/JoinFromInvite';

// Admin pages are code-split: a logged-out visitor on /login should not pull
// the whole admin bundle. React.lazy needs a module with a `default` export,
// so each factory maps the page's named export. App.tsx wraps these routes in
// a <Suspense> boundary. (named → default shim kept inline to avoid per-page
// barrel files.)
const AdminDashboardPage = lazy(() =>
  import('@/core/admin/pages/Dashboard').then((m) => ({ default: m.AdminDashboardPage })),
);
const AdminUsersPage = lazy(() =>
  import('@/core/admin/pages/Users').then((m) => ({ default: m.AdminUsersPage })),
);
const AdminUserDetailPage = lazy(() =>
  import('@/core/admin/pages/UserDetail').then((m) => ({ default: m.AdminUserDetailPage })),
);
const AdminInviteUserPage = lazy(() =>
  import('@/core/admin/pages/InviteUser').then((m) => ({ default: m.AdminInviteUserPage })),
);
const AdminRolesPage = lazy(() =>
  import('@/core/admin/pages/Roles').then((m) => ({ default: m.AdminRolesPage })),
);
const AdminJobsPage = lazy(() =>
  import('@/core/admin/pages/Jobs').then((m) => ({ default: m.AdminJobsPage })),
);
const AdminAuditPage = lazy(() =>
  import('@/core/admin/pages/Audit').then((m) => ({ default: m.AdminAuditPage })),
);
/**
 * Single routes manifest — THE source of truth for both:
 *   - App.tsx, which renders <Route>s grouped by `guard`, and
 *   - Nav.tsx, which renders the (permission-filtered) nav links.
 *
 * Keeping route ↔ nav in one array kills the drift where a page was
 * mounted but never linked (or linked but mounted under the wrong guard).
 * Add a page by appending one entry here.
 *
 * Guard semantics (mirror App.tsx's old layout-route groups 1:1):
 *   - 'public'    — no auth required.
 *   - 'auth'      — any signed-in user (confirmed or not). Used by
 *                   /unconfirmed so an unconfirmed user can still land.
 *   - 'confirmed' — signed in AND email-confirmed.
 *   - 'admin'     — signed in, confirmed, AND Permission.Administer
 *                   (the 0x40000000 sentinel bit, not 0xff).
 *
 * `navLabel` opts a route into the top nav. `navIcon` (a lucide icon
 * component) renders before the label. Routes with a dynamic `:param`
 * segment never belong in the nav, so they simply omit `navLabel`.
 *
 * `requirePermission` lets a non-admin route still gate on a specific
 * bit; admin routes imply Permission.Administer via their guard, so they
 * don't repeat it.
 */
export type { RouteEntry, RouteGuard };

const coreRoutes: RouteEntry[] = [
  // ── Public ────────────────────────────────────────────────────────────
  { path: '/', element: <HomePage />, guard: 'public', navLabel: 'Home' },
  { path: '/about', element: <AboutPage />, guard: 'public', navLabel: 'About' },
  { path: '/login', element: <LoginPage />, guard: 'public' },
  { path: '/register', element: <RegisterPage />, guard: 'public' },
  { path: '/account/check-email', element: <CheckEmailPage />, guard: 'public' },
  { path: '/account/confirm/:token', element: <ConfirmEmailPage />, guard: 'public' },
  // Public on purpose: the link lands in the NEW mailbox, where the user
  // may not have a session. The token itself authenticates. v6 ranks the
  // static /account/change-email (confirmed, below) above this :token
  // segment, so they don't conflict.
  {
    path: '/account/change-email/:token',
    element: <ConfirmChangeEmailPage />,
    guard: 'public',
  },
  { path: '/account/reset-password', element: <RequestResetPage />, guard: 'public' },
  { path: '/account/reset-password/:token', element: <ResetPasswordPage />, guard: 'public' },
  {
    path: '/account/join-from-invite/:token',
    element: <JoinFromInvitePage />,
    guard: 'public',
  },

  // ── Authenticated but possibly unconfirmed ──────────────────────────────
  { path: '/unconfirmed', element: <UnconfirmedPage />, guard: 'auth' },

  // ── Authenticated + confirmed ───────────────────────────────────────────
  { path: '/account', element: <ProfilePage />, guard: 'confirmed' },
  { path: '/account/change-password', element: <ChangePasswordPage />, guard: 'confirmed' },
  { path: '/account/change-email', element: <ChangeEmailPage />, guard: 'confirmed' },
  // ── Admin — gated by Permission.Administer (0x40000000 sentinel) ────────
  {
    path: '/admin',
    element: <AdminDashboardPage />,
    guard: 'admin',
    navLabel: 'Admin',
    navIcon: Shield,
  },
  { path: '/admin/users', element: <AdminUsersPage />, guard: 'admin' },
  { path: '/admin/users/:id', element: <AdminUserDetailPage />, guard: 'admin' },
  { path: '/admin/invite', element: <AdminInviteUserPage />, guard: 'admin' },
  { path: '/admin/roles', element: <AdminRolesPage />, guard: 'admin' },
  { path: '/admin/jobs', element: <AdminJobsPage />, guard: 'admin' },

  // ── Audit — read-only, gated on kAuditRead (0x02) rather than full ──────
  // Administer. A 'confirmed' guard + requirePermission means App.tsx wraps
  // it in a ProtectedRoute for the AuditRead bit and Nav filters the link by
  // it; full admins (the Administer sentinel) satisfy every check, so they
  // see it too.
  {
    path: '/admin/audit',
    element: <AdminAuditPage />,
    guard: 'confirmed',
    requirePermission: Permission.AuditRead,
    navLabel: 'Audit',
    navIcon: ScrollText,
  },
];

/** The core routes plus those of the switched-on modules. */
export function useAppRoutes(): RouteEntry[] {
  return [...coreRoutes, ...useModules().flatMap((m) => m.routes)];
}

/** The permission a guard implies, for nav-link filtering in Nav.tsx. */
export function guardPermission(entry: RouteEntry): number {
  if (entry.guard === 'admin') return Permission.Administer;
  return entry.requirePermission ?? Permission.None;
}
