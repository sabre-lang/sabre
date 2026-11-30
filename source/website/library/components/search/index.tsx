/// Declare Client
'use client';

/// Vendor Modules
import { useI18n } from 'fumadocs-ui/contexts/i18n';
import { useStaticSearch } from 'fumadocs-core/search/client';
import * as Prompt from 'fumadocs-ui/components/dialog/search';

/** Search Dialog Component. */
export interface Search extends Search.Props {}
export function Search(props: Search) {
    const { locale } = useI18n(); // (optional) for internationalization
    const search = useStaticSearch({ locale });

    // construct the search dialog to be used.
    return (
        <Prompt.SearchDialog {...search} {...props}>
            <Prompt.SearchDialogOverlay />
            <Prompt.SearchDialogContent>
                <Prompt.SearchDialogHeader>
                    <Prompt.SearchDialogIcon />
                    <Prompt.SearchDialogInput />
                    <Prompt.SearchDialogClose />
                </Prompt.SearchDialogHeader>
                <Prompt.SearchDialogList items={search.data?.items} />
            </Prompt.SearchDialogContent>
        </Prompt.SearchDialog>
    );
}

export namespace Search {
    //  TYPEDEFS  //

    /** Search Component Properties. */
    export type Props = Prompt.SharedProps;
}
