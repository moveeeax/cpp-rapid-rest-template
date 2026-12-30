import type { FrontModule } from '@/platform/lib/module';
import { billing } from '@/modules/billing';
import { content } from '@/modules/content';

export const modules: FrontModule[] = [content, billing];
