# Translating Bern Ultrahack

1. In the menu, open **Utility** and press **Export Translation Template**.
   The folder `config/yassdv.bern-ultrahack/translations` opens with `template.json.txt`.
2. Rename it to your language code, for example `es-ES.json`, and set `"name"` (e.g. `"Español"`).
3. Translate the values in `"strings"` (keep the keys). Missing keys stay in English.
4. Press **Reload Translations**, then pick your language in **Bern Ultrahack > Language**.
5. To share it with everyone, open a pull request adding your file to `translations/`,
   or open an issue with the file attached.

Keys: `cat.*` = window titles, `hack.<id>` = hack names, `desc.<id>` = descriptions.
