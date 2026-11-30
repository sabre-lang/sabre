/// JSON Modules
import { name, displayName } from '~/configs/extension.json';
import { description as d } from '~/source/website/package.json';

/** The Product Details. */
export namespace Product {
    //  PROPERTIES  //

    /** Underlying product identifier. */
    export const identifier = name;

    /** Available extension typing. */
    export const extension = '.sabre';

    /** The baseline github URL. */
    export const github = 'https://github.com/sabre-lang/sabre';

    /** Assign the associated website description. */
    export const description = d;

    /** Short descriptor name. */
    export const shortName = identifier[0].toUpperCase() + identifier.slice(1);

    /** Long descriptor name. */
    export const longName = displayName;

    /** Denotes the latest Sabre version. */
    export const version = process.env.SABRE_VERSION?.substring(1);

    /** Checks if currently in development. */
    export const development = process.env.NODE_ENV === 'development';
}
