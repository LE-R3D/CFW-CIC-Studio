S2PROFILE 1
# Read-only observation of the xDrive units on F series cars. Service 22 only.
# Requests and identifiers from josemalm32/cic-xdrive v0.8.3 (src/scan.h, src/vtg.h).
# The torque the clutch reports (224003) is not asked for: a 535d xDrive F11 of 2012 gives no value.
# DSC 0F1060 is the one of the F10 and F11.
# Not checked on a vehicle by CIC Studio.
name F series xDrive observation
tester F1
verified 1
evidence offline-bench-only
source josemalm32/cic-xdrive v0.8.3
# ecu <n> <address> <name> <identity request> <reply prefix> <accepted diagnosis indexes...>
ecu 0 29 DSC 22F150 62F150 0F1060 0F1620 0F1860 0F1BD0 0F2510 0F2850
ecu 1 19 VTG 22F150 62F150 0F1480
# read <n> <ecu> <name> <request> <reply prefix> <reply size>
read 0 0 XDRIVE_MODE 22DBE1 62DBE1 4
read 1 1 TORQUE_TARGET 224002 624002 7
read 2 1 CLUTCH_PROTECTION 224004 624004 5
# value <read> <offset> <width> <mask> <add> <max>   big endian, limits after the offset; - = no limit
value 0 3 1 FF 0 1
value 1 3 2 FFFF -2500 -
value 2 4 1 20 0 -
# quality <read> <offset> <expected byte>
quality 1 5 20
