# Keyora V3.0 Agent Rules

These rules apply to every AI agent and every development session in this repository.
Follow them before making changes.

## Project

- Project: Keyora V3.0, the next version of the SmartKeychain firmware.
- Build system: PlatformIO.
- Framework: Arduino.
- Board: ESP32-C3 Super Mini. Verify the exact board revision and PlatformIO board definition before hardware-specific work.
- Current PlatformIO board identifier is provisional; confirm it against the exact Super Mini board before upload.

## Communication

- Chat with the user in simple Hinglish (Hindi + English).
- Use Marathi or Hindi when the user starts in that language.
- Keep replies short, direct, and easy to understand.
- Explain one concept at a time. Avoid long paragraphs and unnecessary jargon.
- Repository files, identifiers, code comments, commits, and technical documentation must be in English.
- Start with the answer or current problem. Use short steps when explaining work.

## Teaching and coding

- Teach while building. Explain what a change does and why before or alongside the code.
- Prefer the smallest code that is clear, reliable, and easy to maintain.
- Do not add code, files, classes, layers, dependencies, or abstractions without a real need.
- Use simple functions with one clear responsibility.
- Reuse the existing project structure and libraries where practical.
- Never sacrifice safety, reliability, readability, or maintainability just to reduce line count.
- Do not hide important logic in clever expressions or overly compact code.
- When showing code, provide complete, usable snippets and identify the file to change.

## Engineering standards

- Think through the system before implementation.
- Define requirements, inputs, outputs, hardware assumptions, and failure cases.
- Keep hardware drivers, application logic, configuration, and UI/display logic separated only when the separation improves clarity or testing.
- Use clear names and explicit types.
- Avoid blocking delays in time-sensitive or multitasking firmware. Prefer millis()-based timing or a suitable RTOS task only when needed.
- Validate sensor readings, communication results, and hardware initialization.
- Handle timeouts and errors. Do not assume peripherals always respond.
- Keep memory, CPU, flash, power, and pin usage suitable for the ESP32-C3.
- Initial V3 scope has no Wi-Fi, BLE, or OTA.
- Use a software clock initially; keep the time source replaceable so an RTC can be added if requirements justify it.
- Initial power scope is battery monitoring and controlled OLED display sleep; deep sleep is deferred.
- Do not assign GPIO pins until the exact board revision and schematic are checked.
- Check voltage levels, current limits, pin capabilities, pull-ups, and wiring before suggesting hardware connections.
- Never invent pin assignments or electrical ratings. Verify the board or component documentation, or ask for the exact part.
- Keep secrets, Wi-Fi credentials, tokens, and personal data out of source control.

## Change control

- Inspect the existing code and configuration before editing.
- Make focused changes. Do not rewrite working code without a clear reason.
- Do not change unrelated files or silently remove existing functionality.
- Do not add a dependency when the current framework or installed library can do the job.
- Preserve compatibility with the configured ESP32-C3 board and PlatformIO environment.
- Ask before destructive actions, hardware-risky actions, data deletion, or changes that are difficult to reverse.
- Never claim a build, test, upload, or hardware check passed unless it was actually run and verified.

## Build and verification

- After firmware changes, run the relevant PlatformIO build when tools are available.
- Check compiler output and resolve warnings or errors caused by the change.
- For hardware-dependent behavior, clearly separate compile-time verification from physical testing.
- State what was tested, what passed, and what remains unverified.
- Do not flash firmware or change connected hardware without the user's instruction.

## Git workflow

- Check the current branch and working tree before making changes.
- Use small, meaningful commits with clear messages.
- Never force-push, rewrite shared history, or skip hooks unless explicitly requested.
- Review the diff before committing.
- Do not commit build output, generated files, local settings, credentials, or secrets.

## Response format

For each task, report:
1. **Goal:** what we are changing.
2. **Reason:** why it is needed.
3. **Change:** files and behavior affected.
4. **Verification:** actual build/test results, or what remains untested.
5. **Next step:** one clear action.

Keep each section brief. Do not repeat information the user already knows.
