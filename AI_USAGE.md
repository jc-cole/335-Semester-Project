# AI and imported code provenance

Use one entry per substantive change. Link the session archive and relevant commit when available; distinguish AI contributions from the student's subsequent changes. Record external code, its source and license, and modifications here too. Git history provides additional evidence but does not replace these notes.

## 2026-11-30 — Codex history setup

- **Tool:** OpenAI Codex. Session identifier: not captured automatically; this conversation predates installation of the logger.
- **Prompt history:** This conversation requested a proposal for automatic Codex prompt, response, action, and change logging, then requested implementation. The complete original conversation must be exported or copied into `docs/ai-history/sessions/` manually; this summary is not a verbatim transcript.
- **AI contribution:** Designed and wrote the history hook, its configuration, the repository instructions, and provenance documentation. See the diff for the exact files and changes.
- **Student changes and learning:** To be filled in by the student after review.
- **Verification:** Hook script exercised with synthetic events; see the final assistant response for results and outstanding setup.

## 2026-11-30 — Logging test file

- **Tool:** OpenAI Codex. Session ID: `01a22efb-8394-7ea2-8fde-b97d0ce3d1ff`.
- **Session archive / prompt history:** [Session archive](docs/ai-history/sessions/01a22efb-8394-7ea2-8fde-b97d0ce3d1ff/). The user requested `LOGTEST.md` with the sentence shown in that file. The prompt event was captured; the final response and Stop event cannot be checked until this turn ends.
- **Files and commit:** `LOGTEST.md` and `AI_USAGE.md`; no commit created.
- **AI contribution:** Created the requested file and recorded this entry.
- **Student changes and learning:** To be filled in by the student after review.
- **Verification:** Checked the captured prompt event and the file contents.

## Entry template

- **Date and tool:**
- **Session archive / prompt history:**
- **Files and commit:**
- **AI or external source contribution:**
- **Source URL and license (if imported code):**
- **Student changes to the contribution:**
- **Verification and what I learned:**
