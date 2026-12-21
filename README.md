# Syllabus Project Template

A starter template and reference implementation for authoring modular, interactive courses within my **Syllabus** ecosystem.

## Overview

A Syllabus repository is a **decoupled, content-first package** designed to store curriculum and interactive learning materials:

- **Multiple Courses Supported**: A single repository can host multiple distinct courses. The root `repository.xml` acts as the master catalog index referencing each course path.
- **Headless by Design**: The repository holds structured course metadata (`.xml`), content documents (`.mdoc` / `.md` markdown), and interactive components (`primitives` and `plugins`). Rendering and exploration are handled by external viewer applications (e.g. Syllabus Explorer / Viewer).
- **Universal & Auditable**: Course structures and lesson materials can be read, searched, or audited directly in any code editor or Git interface without needing a runtime server.
- **Strictly Validated**: Manifests at every hierarchy tier (repository, course, and module) are validated against standard XML schemas (`.xsd`).
- **Secure Sandboxed Primitives**: Interactive UI elements are authored as static HTML snippets or sandboxed Lua scripts that dynamically render HTML nodes without embedded scripts or ad-hoc stylesheets.

---

## Directory Structure

Repositories can contain one or more course folders:

```
├── README.md                   # Repository documentation
├── repository.xml              # Master repository manifest (repository.xsd)
├── course/                     # Course directory (e.g. Course 1)
│   ├── course.xml              # Course manifest (course.xsd)
│   └── module one/             # Module directory
│       ├── module.xml          # Module manifest (module.xsd)
│       └── lesson1.mdoc        # Learning unit content (Markdoc)
├── advanced-course/            # Additional course directory (Course 2)
│   ├── course.xml              # Course manifest (course.xsd)
│   └── ...                     # Modules and units for Course 2
└── syllabus/                   # Framework standards, schemas, and tooling
    ├── syllabus.md             # In-depth architectural specification
    ├── plugins/                # Reusable Lua runtime plugins & utilities
    │   ├── html.lua            # Declarative HTML node builder for Lua primitives
    │   └── plugins.md          # Plugins documentation
    ├── primitives/             # Reusable interactive & visual primitives
    │   └── primitives.md       # Primitives documentation & sandbox guidelines
    ├── schema/                 # XML Schema Definitions (XSD)
    │   ├── common.xsd          # Shared descriptor group (<meta>, <intent>, etc.)
    │   ├── repository.xsd      # Schema for repository.xml
    │   ├── course.xsd          # Schema for course.xml
    │   ├── module.xsd          # Schema for module.xml
    │   └── schema.md           # Schemas guide and syntax references
    ├── scripts/                # Repo-native Lua automation scripts
    │   ├── sample_automation.lua
    │   └── scripts.md          # Scripts overview
    └── dev/                    # Developer tooling & TypeScript Lua runner
        ├── README.md
        ├── package.json
        └── src/                # Runner CLI (native Lua with plugin resolution)
```

---

## Manifest Hierarchy

Each manifest inherits standardized descriptors defined in `syllabus/schema/common.xsd`, including `<meta>`, `<intent>`, `<discoverable>` / `<nondiscoverable>`, and `<visibility>`:

| Manifest                           | Schema           | Description                                                                   |
| ---------------------------------- | ---------------- | ----------------------------------------------------------------------------- |
| [`repository.xml`](repository.xml) | `repository.xsd` | Root catalog listing one or more courses and repository-level metadata.       |
| `course/course.xml`                | `course.xsd`     | Course manifest listing instructional goals, topics, and modules.             |
| `course/module one/module.xml`     | `module.xsd`     | Module manifest organizing individual lesson units and `.mdoc` content files. |

### Cataloging Multiple Courses

In [`repository.xml`](repository.xml), define multiple `<course>` entries under `<courses>` pointing to each course directory:

```xml
<courses>
  <course path="course"/>
  <course path="advanced-course"/>
  <course path="specializations/intro-to-graphics"/>
</courses>
```

---

## Interactive Primitives & Plugins

Interactive components embedded inside `.mdoc` documents follow strict sandboxing rules:

- **Formats**: Written as either static HTML fragments (`.html`) or dynamic Lua scripts (`.lua`).
- **Sandbox Security**:
  - No `<script>` tags or inline JavaScript event handlers (`onclick`, etc.).
  - No `<style>` tags or inline CSS attributes (`style="..."`).
  - Styling is handled through semantic CSS classes (`class="..."`) managed by the host viewer.
- **Lua Environment**:
  - Scripts export a `render(params)` function returning structured HTML.
  - Automatically have access to helper libraries in `syllabus/plugins/` (such as `require("html")`).

---

## Getting Started & Customization

1. **Clone or Use as Template**: Clone this repository to scaffold a new Syllabus course package.
2. **Configure Manifests**:
   - Update [`repository.xml`](repository.xml) with your repository title, metadata, and all course paths (add a `<course path="..."/>` entry for each course in the repo).
   - In each course folder, customize `course.xml` with its unique `id`, titles, goals, and included module paths.
   - Define module units and lessons inside each module's `module.xml`.
1. **Add Lessons**: Create `.mdoc` files for each lesson unit and reference them in the corresponding `module.xml` under `<units><unit file="..."/></units>`.
2. **Add More Courses**: Simply create additional course directories (each with its own `course.xml` and modules) and add them to `<courses>` in `repository.xml`.
3. **Validate Manifests**: You can validate all XML files against their respective XSD schemas using standard XML tooling or PowerShell:
   ```powershell
   # Example PowerShell validation
   $settings = New-Object System.Xml.XmlReaderSettings
   $settings.ValidationType = [System.Xml.ValidationType]::Schema
   $schemas = New-Object System.Xml.Schema.XmlSchemaSet
   $schemas.Add("", (Resolve-Path "syllabus/schema/repository.xsd").Path) | Out-Null
   $settings.Schemas = $schemas
   $reader = [System.Xml.XmlReader]::Create((Resolve-Path "repository.xml").Path, $settings)
   while ($reader.Read()) {}
   $reader.Close()
   ```

---

## License

This project is licensed under the terms defined in the [LICENSE](LICENSE) file.
