"""Build the two print-ready Checkpoint 1 binder PDFs.

Run from the repository root with a Python environment containing ReportLab.
The PDFs are generated artifacts; edit this source to revise their content.
"""

from pathlib import Path
from xml.sax.saxutils import escape

from reportlab.lib import colors
from reportlab.lib.enums import TA_CENTER, TA_LEFT
from reportlab.lib.pagesizes import letter
from reportlab.lib.styles import ParagraphStyle, getSampleStyleSheet
from reportlab.lib.units import inch
from reportlab.platypus import (
    HRFlowable,
    KeepTogether,
    PageBreak,
    Paragraph,
    Preformatted,
    SimpleDocTemplate,
    Spacer,
    Table,
    TableStyle,
)


ROOT = Path(__file__).resolve().parents[1]
OUTPUT = ROOT / "output" / "pdf"
PAGE_WIDTH, PAGE_HEIGHT = letter
MARGIN = 0.62 * inch
CONTENT_WIDTH = PAGE_WIDTH - 2 * MARGIN

INK = colors.HexColor("#20252B")
MUTED = colors.HexColor("#56616B")
RULE = colors.HexColor("#C7CED4")
PALE = colors.HexColor("#F0F3F5")
WHITE = colors.white


def styles():
    base = getSampleStyleSheet()
    return {
        "eyebrow": ParagraphStyle(
            "Eyebrow", parent=base["Normal"], fontName="Helvetica-Bold",
            fontSize=8, leading=10, textColor=MUTED, spaceAfter=4,
        ),
        "title": ParagraphStyle(
            "TitleCustom", parent=base["Title"], fontName="Helvetica-Bold",
            fontSize=19, leading=22, textColor=INK, alignment=TA_LEFT,
            spaceAfter=4,
        ),
        "subtitle": ParagraphStyle(
            "SubtitleCustom", parent=base["Normal"], fontName="Helvetica",
            fontSize=9, leading=12, textColor=MUTED, spaceAfter=12,
        ),
        "section": ParagraphStyle(
            "SectionCustom", parent=base["Heading2"], fontName="Helvetica-Bold",
            fontSize=10.4, leading=13, textColor=INK, spaceBefore=10,
            spaceAfter=5,
        ),
        "body": ParagraphStyle(
            "BodyCustom", parent=base["BodyText"], fontName="Helvetica",
            fontSize=9, leading=12.6, textColor=INK, spaceAfter=5,
        ),
        "small": ParagraphStyle(
            "SmallCustom", parent=base["BodyText"], fontName="Helvetica",
            fontSize=7.7, leading=10.3, textColor=INK, spaceAfter=3,
        ),
        "label": ParagraphStyle(
            "LabelCustom", parent=base["BodyText"], fontName="Helvetica-Bold",
            fontSize=8, leading=10.3, textColor=INK,
        ),
        "code": ParagraphStyle(
            "CodeCustom", parent=base["Code"], fontName="Courier",
            fontSize=7.6, leading=10, textColor=INK,
        ),
        "question": ParagraphStyle(
            "QuestionCustom", parent=base["BodyText"], fontName="Helvetica",
            fontSize=8.9, leading=12.5, textColor=INK, spaceAfter=7,
        ),
    }


S = styles()


def p(text, style="body"):
    return Paragraph(escape(text), S[style])


def rich(markup, style="body"):
    return Paragraph(markup, S[style])


def heading(text):
    return p(text, "section")


def bullet(text):
    return rich("&#8226; " + escape(text), "body")


def code_box(lines):
    pre = Preformatted("\n".join(lines), S["code"])
    box = Table([[pre]], colWidths=[CONTENT_WIDTH])
    box.setStyle(
        TableStyle(
            [
                ("BACKGROUND", (0, 0), (-1, -1), PALE),
                ("BOX", (0, 0), (-1, -1), 0.5, RULE),
                ("LEFTPADDING", (0, 0), (-1, -1), 9),
                ("RIGHTPADDING", (0, 0), (-1, -1), 9),
                ("TOPPADDING", (0, 0), (-1, -1), 7),
                ("BOTTOMPADDING", (0, 0), (-1, -1), 7),
            ]
        )
    )
    return box


def info_table(rows, widths=(1.4 * inch, CONTENT_WIDTH - 1.4 * inch)):
    data = [[p(left, "label"), p(right, "small")] for left, right in rows]
    table = Table(data, colWidths=list(widths), hAlign="LEFT")
    table.setStyle(
        TableStyle(
            [
                ("VALIGN", (0, 0), (-1, -1), "TOP"),
                ("ROWBACKGROUNDS", (0, 0), (-1, -1), [WHITE, PALE]),
                ("LINEBELOW", (0, -1), (-1, -1), 0.5, RULE),
                ("LEFTPADDING", (0, 0), (-1, -1), 7),
                ("RIGHTPADDING", (0, 0), (-1, -1), 7),
                ("TOPPADDING", (0, 0), (-1, -1), 5),
                ("BOTTOMPADDING", (0, 0), (-1, -1), 5),
            ]
        )
    )
    return table


def footer(canvas, doc):
    canvas.saveState()
    canvas.setStrokeColor(RULE)
    canvas.setLineWidth(0.5)
    canvas.line(MARGIN, 40, PAGE_WIDTH - MARGIN, 40)
    canvas.setFont("Helvetica", 7.5)
    canvas.setFillColor(MUTED)
    canvas.drawString(MARGIN, 28, "Race Pedal Sensor V1  |  Checkpoint 1  |  2026-09-18")
    canvas.drawRightString(PAGE_WIDTH - MARGIN, 28, f"Page {doc.page}")
    canvas.restoreState()


def document(path, title, story):
    doc = SimpleDocTemplate(
        str(path), pagesize=letter, rightMargin=MARGIN, leftMargin=MARGIN,
        topMargin=0.57 * inch, bottomMargin=0.68 * inch,
        title=title, author="Race Pedal Sensor project",
    )
    doc.build(story, onFirstPage=footer, onLaterPages=footer)


def race_engineer_record():
    story = [
        p("RACE ENGINEER / FIELD RECORD", "eyebrow"),
        p("Checkpoint 1 - ESP32-S3 USB proof", "title"),
        p("Friday, September 18, 2026  |  Physical gate: PASS  |  Teach-back gate: PASS", "subtitle"),
        info_table(
            [
                ("Board", "Unexpected Maker FeatherS3[D], Adafruit product 6399; PlatformIO target um_feathers3."),
                ("Connection", "Windows PC -> USB-C data cable -> one FeatherS3. No IMU, SD, battery, external button, or external LED connected."),
                ("Firmware", "Race Pedal Sensor V1 minimal boot/heartbeat application, built from src/main.cpp with the Arduino framework."),
                ("Serial", "Windows identified the board as USB Serial Device (COM3) during this test; 115200 monitor setting. COM number may change later."),
            ]
        ),
        heading("Observed evidence"),
        bullet("Fresh build succeeded for the correct um_feathers3 board target."),
        bullet("Upload to COM3 succeeded; esptool verified hashes of written flash data."),
        bullet("After RESET, the serial monitor displayed increasing uptime and heartbeat count at approximately one-second intervals."),
        code_box(
            [
                "[BOOT] Uptime:  8071 ms | heartbeat count: 6",
                "[BOOT] Uptime:  9071 ms | heartbeat count: 7",
                "[BOOT] Uptime: 10071 ms | heartbeat count: 8",
                "[BOOT] Uptime: 11071 ms | heartbeat count: 9",
            ]
        ),
        heading("Repeat the bench check"),
        code_box(
            [
                "py -m platformio run",
                "py -m platformio device list",
                "py -m platformio run -t upload --upload-port COM3",
                "py -m platformio device monitor --port COM3 --baud 115200",
            ]
        ),
        p("Use the currently listed board COM port, not COM3 by assumption. Press RESET if the newly flashed application does not start or the monitor needs the banner again.", "small"),
        heading("What this checkpoint does not prove"),
        p("No BNO085 readings, 200 Hz sampling, angle estimation, button input, state machine, SD logging, second device, synchronization, battery operation, or wearable retention has been tested. The heartbeat is not a sensor reading."),
        heading("Next safe gate - Checkpoint 2"),
        p("Verify exact FeatherS3[D] and BNO085 pinouts from their board documentation before connecting one IMU. Keep USB power for the first sensor test. Build, upload, observe initialization over Serial, then perform the Checkpoint 2 teach-back before advancing."),
        HRFlowable(width="100%", thickness=0.5, color=RULE, spaceBefore=6, spaceAfter=4),
        p("Record source: user-observed PlatformIO build/upload and COM3 monitor output, 2026-09-18. Project source: platformio.ini and src/main.cpp. Official board setup: esp32s3.com/getting-started.html", "small"),
        heading("Field notes"),
        HRFlowable(width="100%", thickness=0.5, color=RULE, spaceBefore=14, spaceAfter=14),
        HRFlowable(width="100%", thickness=0.5, color=RULE, spaceBefore=14, spaceAfter=14),
        HRFlowable(width="100%", thickness=0.5, color=RULE, spaceBefore=14, spaceAfter=14),
    ]
    document(OUTPUT / "checkpoint-1-race-engineer-record.pdf", "Checkpoint 1 Race Engineer Record", story)


def learning_guide():
    story = [
        p("C++ & EMBEDDED LEARNING / FIELD NOTES", "eyebrow"),
        p("Checkpoint 1 - what you proved", "title"),
        p("A print-friendly reference for the first FeatherS3 firmware test. No sensor is involved yet.", "subtitle"),
        heading("The evidence ladder"),
        info_table(
            [
                ("Build", "run compiles the project and creates firmware; it does not contact the board."),
                ("Upload", "run -t upload writes that firmware to the board; success proves the transfer, not program behavior."),
                ("Observe", "device monitor displays Serial text from the running board; the heartbeat confirmed boot and USB communication."),
            ]
        ),
        heading("C++ ideas visible in src/main.cpp"),
        info_table(
            [
                ("#include", "Arduino.h supplies framework declarations to this source file. Our own functions need their own declarations/headers when split across files."),
                ("void", "A declared return type meaning the function produces no return value. setup() and loop() are void functions."),
                ("Call", "Serial.println(\"hello\") invokes the println method now; \"hello\" is its argument."),
                ("Lifecycle", "The Arduino framework calls setup() once, then calls loop() repeatedly. File order is not what causes that behavior."),
                ("State", "lastHeartbeatMs and heartbeatCount retain values while the program runs; the interval is a constant."),
            ]
        ),
        heading("The heartbeat does not block the loop"),
        code_box(
            [
                "const unsigned long nowMs = millis();",
                "if (nowMs - lastHeartbeatMs >= 1000) {",
                "  lastHeartbeatMs = nowMs;",
                "  ++heartbeatCount;",
                "  Serial.println(heartbeatCount);",
                "}",
            ]
        ),
        p("millis() reports elapsed time since boot. The subtraction asks how long it has been since the last print. At 3500 ms after a 3000 ms print, only 500 ms have passed: no print. At 4000 ms, 1000 ms have passed: print. The one delay(1000) in setup() pauses startup only once."),
        heading("Communication layers"),
        info_table(
            [
                ("USB-C", "The physical connector and cable used by this board."),
                ("COM3", "Windows' software name for this board's USB serial endpoint during the test; it is not the connector itself."),
                ("UART", "A different hardware serial signaling method using TX/RX. A UART device can also appear as a COM port through an adapter."),
                ("115200", "The monitor's serial-speed setting. For this USB Serial/JTAG connection it does not set physical USB speed or heartbeat frequency."),
            ]
        ),
        PageBreak(),
        p("CHECKPOINT 1 / SELF-TEST", "eyebrow"),
        p("Teach it back", "title"),
        p("Answer in your own words. Look at src/main.cpp if needed; understanding matters more than memorizing syntax.", "subtitle"),
        rich("<b>1.</b> What is the difference between building, uploading, and monitoring? Which observation proved the program was actually running?", "question"),
        rich("<b>2.</b> What did void mean in void setup()? What is the argument in Serial.println(\"hello\")?", "question"),
        rich("<b>3.</b> If the last heartbeat was at 3000 ms and the interval is 1000 ms, why is 3500 too early but 4000 ready?", "question"),
        rich("<b>4.</b> Why did the CIRCUITPY drive disappear? What is the name of the replacement firmware?", "question"),
        rich("<b>5.</b> How do USB-C, COM3, a serial monitor, and UART differ? Does baud set heartbeat frequency?", "question"),
        rich("<b>6.</b> What did the heartbeat prove, and what does it not prove about the BNO085 or SD card?", "question"),
        heading("Practice a tiny change on paper first"),
        p("Predict the behavior if kHeartbeatIntervalMs changes from 1000 to 500. Then sketch a second independent two-second check using its own last-time variable. Do not place delay(2000) in loop()."),
        heading("Troubleshooting pattern to remember"),
        bullet("Identify the board's current COM port from its USB hardware ID and description; do not assume the old number."),
        bullet("If the monitor cannot open it, check for another program using the port, press RESET, and list devices again."),
        bullet("Keep the exact error text for diagnosis; memorizing the code is unnecessary."),
        heading("Why these ideas transfer"),
        info_table(
            [
                ("CUDA / AI", "C++ types, calls, memory, and timing later support CPU/GPU work and reliable performance measurements."),
                ("Data / ML", "Distinguish a successful file write from valid data; preserve raw samples, units, and monotonic timestamps."),
                ("Robotics", "Use non-blocking loops, explicit device states, and observed sensor evidence rather than assumptions."),
            ]
        ),
        heading("Notes"),
        HRFlowable(width="100%", thickness=0.5, color=RULE, spaceBefore=13, spaceAfter=18),
        HRFlowable(width="100%", thickness=0.5, color=RULE, spaceBefore=13, spaceAfter=18),
        HRFlowable(width="100%", thickness=0.5, color=RULE, spaceBefore=13, spaceAfter=18),
        p("Further practice: docs/checkpoint-1-llm-practice.md. Official reference: esp32s3.com/getting-started.html and docs.platformio.org/en/stable/core/userguide/device/cmd_monitor.html", "small"),
    ]
    document(OUTPUT / "checkpoint-1-learning-guide.pdf", "Checkpoint 1 Learning Guide", story)


def main():
    OUTPUT.mkdir(parents=True, exist_ok=True)
    race_engineer_record()
    learning_guide()
    for path in sorted(OUTPUT.glob("checkpoint-1-*.pdf")):
        print(f"Created {path}")


if __name__ == "__main__":
    main()
