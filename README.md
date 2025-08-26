# monitor

A cli tool to monitor Linux sys proc files

```ini
[common]
interval=200

[memfree]
path=/proc/meminfo
pattern=^MemFree: *(\d+) kB
match=0
```
