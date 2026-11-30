/// Vendor Modules
import fumadocs from 'fumadocs-ui/mdx';
import { MDXComponents } from 'mdx/types';

/// Website Modules
import { Anchor, Callout, Example, Install, Portal } from '@/website/components';

/** Gets the defaulted list of components. */
export function Components(components?: MDXComponents): MDXComponents {
    // prepare the builting components now
    const builtins: MDXComponents = {
        // baseline override components
        a: Anchor,
        blockquote: Callout as any,

        // components supposedly missing
        Example: Example,
        Install: Install,
        Portal: Portal,
    };

    // and merge all the outgoing components now
    return { ...fumadocs, ...builtins, ...components };
}
