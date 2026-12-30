S2PROFILE 1
# Read-only observation of the xDrive units on F series cars. Service 22 only.
# Requests and identifiers from josemalm32/cic-xdrive v0.8.3 (src/scan.h, src/vtg.h).
# The torque the clutch reports (224003) is not asked for: a 535d xDrive F11 of 2012 gives no value.
# Up to 0.9.13 the state of the DSC was 22DBE1 of the DSC. That is LMV_FUNKTION, whether the xDrive clutch is in use: it stays
# 1 whatever the DSC button does. The button is seen in STATUS_FAHRDYNAMIK of the ICM, 22DC12 (icmql.prg and icm_25.prg, table
# TAB_FAHRDYNAMIK: 1 traction, 2 comfort, 3 normal, 4 sport, 5 sport+, 6 DSC off, 7 eco). Its indexes are not known: * takes any.
# CLUTCH_PROTECTION is TAB_4004_4 of lmv_01.prg: the transfer case guards itself against heat. It has nothing to do with the DSC.
# Not checked on a vehicle by CIC Studio.
name F series xDrive observation
tester F1
verified 1
evidence offline-bench-only
source josemalm32/cic-xdrive v0.8.3
# ecu <n> <address> <name> <identity request> <reply prefix> <accepted diagnosis indexes...>
ecu 0 1C ICM 22F150 62F150 *
ecu 1 19 VTG 22F150 62F150 0F1480
# read <n> <ecu> <name> <request> <reply prefix> <reply size>
read 0 0 DRIVE_DYNAMICS 22DC12 62DC12 4
read 1 1 TORQUE_TARGET 224002 624002 7
read 2 1 CLUTCH_PROTECTION 224004 624004 5
# value <read> <offset> <width> <mask> <add> <max>   big endian, limits after the offset; - = no limit
value 0 3 1 FF 0 7
value 1 3 2 FFFF -2500 -
value 2 4 1 20 0 -
# quality <read> <offset> <expected byte>
quality 1 5 20
