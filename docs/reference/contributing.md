<!-- book-nav -->
[📖 Book home](../../README.md) · [Start here](../start-here/README.md) · [Decisions](../decisions/README.md) · [Glossary](glossary.md)

# Editing this book

The book is plain Markdown that GitHub renders on its own. There is nothing to install or build.

## Rules of thumb

- **Every folder gets a `README.md`.** GitHub shows it below the file list, so it's the first thing people see. Say what's in the folder, why, and link to related chapters.
- **Put images next to what they describe**, in an `images/` folder (for example `power/switches/images/`).
- **Use relative links** (`../gate_driver/README.md`), so they work on any branch and in a downloaded copy.
- **Every major choice gets a row** in the [decision log](../decisions/README.md).
- **Tag requirements** with their IDs (`HV-2`, `LV-4`, KSM 12).
- **Name outside reviewers by role**, not by person or company.
- Keep the **Previous / Next** links at the bottom of each chapter in book order when you add a chapter.

## Edit on github.com

Open any `.md` file and click the pencil icon. Use **Preview** to check formatting, then commit. Good for small fixes.

## Edit locally

VS Code's Markdown preview (Ctrl+Shift+V) shows almost exactly what GitHub will show, including diagrams with the "Markdown Preview Mermaid Support" extension.

## Formatting cheat sheet

**Callout boxes**

```markdown
> [!NOTE]
> Useful information.

> [!TIP]
> A helpful hint.

> [!IMPORTANT]
> **TODO**
>
> Something still to do.

> [!WARNING]
> Something that could go wrong.

> [!CAUTION]
> Something dangerous.
```

**Math** (rendered by GitHub)

```markdown
Inline: $P = I^2 R$

Block:
$$
P_{sw} = f_{sw}\,(E_{on} + E_{off})
$$
```

**Diagrams** (Mermaid, rendered by GitHub)

````markdown
```mermaid
flowchart LR
  A[Battery] --> B[Inverter] --> C[Motor]
```
````

**Images with a caption, centered and sized**

```html
<p align="center">
  <img src="images/pcb-iso.png" width="600" alt="HV board">
  <br><em>Caption here</em>
</p>
```

**Checklists**: `- [ ] item` and `- [x] done item`

**Collapsible sections**

```html
<details>
<summary>Click to expand</summary>

Hidden content (leave a blank line after the summary).

</details>
```

## Update the hardware images

Schematic and PCB images are generated from KiCad so nobody has to screenshot them:

```bash
bash scripts/export_kicad.sh power/switches/HV_mosfets_V1 HV_mosfets_V1 power/switches/images
```

Arguments: KiCad project folder, project name, output folder. It needs KiCad 10's `kicad-cli` on your PATH (on Windows, run it in Git Bash with `C:\Program Files\KiCad\10.0\bin` on your PATH), or Docker. Re-run it whenever a board changes and commit the new images.

## Templates

- [Test report](../templates/test-report.md)
- [Decision record](../templates/decision-record.md)

<!-- book-nav -->
---

| ← Previous | Next → |
|:---|---:|
| [Bill of materials](../bom.md) |  |
