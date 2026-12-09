# Device profile — BlackBerry KEYone BBB100-1

**Collection status: NOT YET VERIFIED FROM THE PHYSICAL DEVICE (2026-12-09).**

## Owner-reported

| Field | Current value | Evidence |
| --- | --- | --- |
| Device | BlackBerry KEYone | Owner report |
| Model variant | BBB100-1 | Owner report |
| Android release | 8.1.0 | Owner report |

The owner-reported properties are starting information, **not** an independently acquired ADB or firmware fingerprint.

## Unknown — do not infer

- Android build ID and complete fingerprint
- Android security patch date
- Kernel version, build timestamp, architecture and relevant config
- Device-reported model identifier
- SELinux enforcing/permissive state
- Verified boot and flash lock state
- Relevant driver/patch applicability

Do **not** copy Android build values from published BBB100-2 or BBB100-3 reports into this table.

## Read-only inspection when needed

Connect and authorize **only the owner's** device. These commands query properties without changing it:

```sh
adb devices -l
adb shell getprop ro.product.model
adb shell getprop ro.build.display.id
adb shell getprop ro.build.version.release
adb shell getprop ro.build.version.security_patch
adb shell getprop ro.build.fingerprint
adb shell uname -a
adb shell getenforce
adb shell getprop ro.boot.verifiedbootstate
adb shell getprop ro.boot.flash.locked
adb shell id
```

Some properties may be blank or unavailable. A blank result must remain unknown.

**Privacy:** `adb devices -l` may reveal a serial number. Do not commit serial numbers, IMEI, phone number, unique IDs, user data, or the raw unreviewed terminal capture. Summarize non-identifying observations and record the inspection date.

No commands above execute exploits, elevate privileges, or write partitions.

## Comparison rule

Only compare a candidate vulnerability to this BBB100-1 after gathering the **actual** profile; matching the Android major version alone is insufficient.
