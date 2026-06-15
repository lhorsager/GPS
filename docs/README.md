# GPS RTK Documentation Vault

This folder is an Obsidian vault for the GPS RTK project. Open **this folder** (`docs/`) in Obsidian, not the repository root.

## Conventions

- **Start here:** [[Home]]
- **Linking:** Use `[[wikilinks]]` between notes. Prefer descriptive note titles over generic names like "notes-2".
- **Decisions:** Record significant choices in `system/decisions/` using the [[Decision Record]] template.
- **Status tags:** Use `#status/draft`, `#status/review`, or `#status/approved` in note front matter or inline as needed.
- **Attachments:** Store images, PDFs, and exports in `attachments/` and link from notes.

## Folder layout

| Folder | Purpose |
|--------|---------|
| `system/` | Requirements, architecture, interfaces, project decisions |
| `hardware/` | GNSS, RF, power, PCB, BOM, test & validation |
| `firmware/` | RTK stack, drivers, config, OTA, diagnostics |
| `software/` | Host apps, APIs, logging, provisioning tools |
| `enclosure/` | Mechanical design, materials, IP rating, mounting |
| `references/` | Datasheets, standards, external links |
| `templates/` | Reusable note templates |
| `attachments/` | Binary assets referenced from notes |

## Shared vault settings

Core Obsidian settings (`.obsidian/`) are committed so the team shares plugins and template paths. Personal layout files (`workspace.json`, etc.) are gitignored.
