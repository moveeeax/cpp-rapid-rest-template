export const contentKeys = {
  /** `filter` is the serialised active filter; the bare prefix matches every variant. */
  posts: (filter?: string) =>
    filter === undefined ? (['admin', 'posts'] as const) : (['admin', 'posts', filter] as const),
  media: () => ['admin', 'media'] as const,
};
