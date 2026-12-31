S2PROFILE 2
# Read-only observation of the transfer case of E series cars with xDrive. KWP services 1A 80, 21 and 22 only.
# Requests, indexes and scales from josemalm32/cic-xdrive v0.8.5 (src/scan.h, src/vtg.h), which takes them from the BMW files
# VGSG90, VGSG70 and LMV_84. The functions of that project that switch xDrive or clear faults are not here.
# Asked only when neither unit of xdrive.profile, the one of the F series, has ever answered.
# The state of the DSC button is not known for these cars. An index that is not in the list is shown and never read.
# Not checked on a vehicle by CIC Studio.
name E series xDrive observation
verified 1
evidence offline-bench-only
source josemalm32/cic-xdrive v0.8.5
# ecu <address> <name> <identity request> <reply prefix>
ecu 19 VTG 1A80 5A80
# unit <n> <name> <diagnosis indexes...>
unit 0 VGSG 0950 0D60
unit 1 LMV 1230
# read <unit> <name> <request> <reply prefix> <smallest reply> <greatest reply>
# In this order for every unit: torque of the front axle, torque asked for, state of the clutch.
read 0 TORQUE 2109 6109 4 64
read 0 TARGET 2108 6108 4 64
read 0 CLUTCH 2101 6101 3 64
read 1 TORQUE 224003 624003 5 5
read 1 TARGET 224002 624002 5 5
read 1 CLUTCH 224004 624004 5 5
# The torque is a big endian word after the prefix, in 10/256 Nm. The clutch: state in the low half of a byte and fault in the high
# one (VGSG), or a byte for each (LMV). 8 and more are not states.
