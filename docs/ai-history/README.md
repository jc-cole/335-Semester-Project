# Codex history and attribution

The archive stores sensitive raw data. Review it before adding it to Git or sharing it: prompts, transcripts, paths, command output, and tool arguments may contain private information or credentials. Never commit credentials; remove them carefully and document any redaction. The `sessions/` directory is intended to be committed after review.

## Setup

1. Copy `scripts/codex-hooks.json` to `.codex/hooks.json` without overwriting existing hooks; merge configurations if one already exists. The script requires Python 3 and Git.
2. Start or restart Codex in this trusted project. In the CLI use `/hooks` to review and trust each definition; in the desktop app use Review hooks or Settings > Hooks. New or changed hooks may need review again. Hooks must be enabled in the installed Codex version.
3. Start a new session, submit a harmless prompt, and check that `sessions/<session-id>/` has a prompt event. After Codex finishes, check for a Stop event and `transcript.raw`, and confirm that the transcript contains the prompt, final response, and relevant actions. If it does not, preserve the conversation using the surface's export or copy feature and record the gap in `AI_USAGE.md`. Do not assume that all Codex surfaces support these local hooks.
4. Review the archive, update `AI_USAGE.md`, and commit the archive, ledger, and relevant code together. Record your subsequent changes and learning yourself.

Each event is a timestamped JSON file containing the hook input. The latest `transcript.raw` is a byte-for-byte snapshot of the transcript file when available; its format and coverage depend on Codex and can change. A Stop event also records the provided final assistant message. SessionEnd and interruption snapshots are best effort; a crash, disabled or untrusted hooks, unavailable transcript, timing, an unsupported surface, or errors can leave gaps. Codex should report hook failures, but check the archive regularly. Session IDs link the event files and transcript; use the IDs in the ledger. The transcript may include activity from outside this repository in a resumed session.

This setup cannot capture conversations before it was enabled. Export or copy this setup conversation and any earlier relevant AI conversations here, clearly identify missing material, and maintain provenance for other AI tools separately. Never fabricate missing history.

For non-interactive CLI use, `codex exec --json` can emit an event stream. If using a separate wrapper, save the exact prompt and JSONL output together and verify they are complete; this does not automatically cover interactive sessions. See [OpenAI's hooks documentation](https://learn.chatgpt.com/docs/hooks) and [non-interactive mode documentation](https://learn.chatgpt.com/docs/non-interactive-mode).
