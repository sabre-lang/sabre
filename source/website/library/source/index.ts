/// Vendor Modules
import { loader, StaticSource, update, VirtualFile } from 'fumadocs-core/source';
import { toFumadocsSource } from 'fumadocs-mdx/runtime/server';
import { DocsCollectionEntry } from 'fumadocs-mdx/runtime/server';
import { lucideIconsPlugin } from 'fumadocs-core/source/plugins/lucide-icons';

/// Collections Modules
import * as Collections from '@/collections/server';

/// Website Modules
import { Product } from '@/website/product';

/// Registry Modules
import { Registry as Crate } from '@/website/crate/registry';
import { Registry as Builtins } from '@/website/builtins/registry';

/** Source Loaders Available. */
export namespace Source {
    //  PROPERTIES  //

    /** Available source plugins. */
    const m_plugins = [lucideIconsPlugin()];

    export const blog = loader(m_filter(toFumadocsSource(Collections.blog, [])), m_options('/blog'));
    export const proposals = loader(m_filter(toFumadocsSource(Collections.proposals, [])), m_options('/proposals'));

    export const builtins = m_rebuild('builtins', Collections.builtins);
    export const crates = m_rebuild('crates', Collections.crates);

    /** Documentation Loader. */
    export const docs = loader(
        { builtins, crates, docs: m_filter(Collections.docs.toFumadocsSource()) },
        m_options('/'),
    );

    //  PRIVATE METHODS  //

    /**
     * Constructs a set of suitable loader options.
     * @param baseUrl                   Base URL.
     */
    function m_options(baseUrl: string) {
        return { baseUrl, plugins: m_plugins } as const;
    }

    /**
     * Handles rebuilding the `toc` based on dynamic content.
     * @param baseDir                   Base directory.
     * @param entries                   Entries collection.
     */
    function m_rebuild<K extends string, S extends DocsCollectionEntry<K>>(baseDir: K, entries: S) {
        // prepare the source details to be used now
        let source = entries.toFumadocsSource({ baseDir });

        // transform our items as necessary
        if (baseDir === 'crates') source = Crate.transform(source) as any;
        if (baseDir === 'builtins') source = Builtins.transform(source) as any;

        // finally return the resolved source
        return m_filter(source);
    }

    /**
     * Handles filtering sources.
     * @param source                    Source to filter.
     */
    function m_filter<T extends StaticSource>(source: T): T {
        // prepare the internal draft filter
        const filter = (file: VirtualFile) => {
            if (file.type === 'meta') return true;
            if (Product.development) return true;
            if (!('draft' in file.data)) return true;
            return !file.data.draft; // final validation
        };

        // and rebuild our incoming source now
        return update(source)
            .files((files) => files.filter(filter))
            .build() as T;
    }
}
