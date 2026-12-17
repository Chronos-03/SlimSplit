# SplitV2.0

<!-- Final CAD Images -->
![Final CAD Render 1](Images/CAD1.png)
![Final CAD Render 2](Images/CAD2.png)
![Final CAD Render 3](Images/CAD3.png)
![Final CAD Render 4](Images/CAD4.png)

A portable Split keyboard which is powered by the XIAO Seed nrf5420. Its a minamilist keyboard which uses the choch V2 keys from the kalih and the main keyfeature of this keyboard is the keys which is the lastest law profile keys which drastically reduces the thickness of the keybaord and help in the speed typing and thei keybaord also have the battery sense and also these are wireless keybaord with the custom top layer for the tight fitting and securing 


## Features & Hardware Design

[Full Schematic](Images/Schematics1.png)
[Full Schematic](Images/Schematic2.png)

### 21-Key Matrix 
Features a 21-key tactile Kalih ChocV2 keys with the kalih hot swapable features paired with the fast switching diode, the keyabord have the kalih hot swapable which allows you to change the keys when u want and what type of the keys you want to use , whole keyboard is controlled by the XIAO Seeed nrf5420 with the inbuilt battery which can be charged by any Type Charger. Same  duplicate schematic is for the both side of the keyboard.

![21-Key Matrix](Images/Keys.png)

### Power & Battery
It is powered by the 5000 lipo recchargable batteryw it the in built custm battey sense circuit having 801 and 200k resistor for both the circuit , which will give you  the battery chagring percentage also it will give u the warning when u have below 10 percent of the charge, the battery charging is handling by. XIAO  nrf52480 itself. I use the test point to connect the battery with the pcb.

![Power & Battery Schematic](Images/BAttery%20sense.png)
![Power & Battery Schematic](Images/Batterysense1.png)

### Microcontroller (XIAO nRF52840)

The Seeed Studio XIAO nRF52840 (XIAO-nRF52840-SMD) serves as the main controller, providing Bluetooth Low Energy (BLE 5.0) wireless connectivity, ultra-low-power sleep modes, onboard USB-C LiPo charging, and 12-bit SAADC battery sensing.

![ESP32-S3 Microcontroller Schematic](Images/MICROCONTROLLER.png)

---

## PCB Layout & Specifications
The hardware is built on a custom **2-layer FR4 PCB** measuring approximately **300mm x 100mm**. Both Top and Bottom layers feature continuous **Ground (`GND`) copper pours** and with the mouse bite hole for the easy manufacturing and easy snap off

![PCB Layout & Copper Pour](Images/PCB1.png)
![PCB Layout & Copper Pour](Images/PCB2.png)
![PCB Layout & Copper Pour](Images/PCB3.png)
![PCB Layout & Copper Pour](Images/PCB4.png)
![PCB Layout & Copper Pour](Images/PCB5.png)

---

## CAD & 3D-Printed Enclosure
To fit on standard desktop 3D printer beds despite its 300mm+ width, the enclosure is split into **4 modular sections**:
* **Top Left**
* **Top Right**
* **Bottom Left**
* **Bottom Right **

### Enclosure Assembly Instructions

1. **XIAO SEED nRF52840**
   To keep the keyboard I have installed the module sperated from the pcb and use the jumper wire to attach them , so first carefully attach all the connection using jumper wire and make sure to cross check all the soldering point solid and strong the use the doble side tape recommended 3M heavy duty tape and thne use it to stick the module on the bottom plate matching th type 3 cutout hole on the wall of the bottom plate.And then tight the keybaord using the screw matching the screw holes on the bottom plate.

1. **Top plate**
   For the top plate u can see the pillars on the border with the 3mm diameter holes which is for the M2 x 3mm  heatset then use the heatset and carefully installed into the holes of the each pillar which is used for the attaching the top plate to the bottom plate.  

   ![Top plate](Images/Pillar.png)

2. **Top to the bottom**
   To attach the top to the bottom match the top plate pillar with the pillar space of the bottom plate and insert to the their repective cut out on the bottom plate and to secure the bottom plate with the top plate use the grub screw with the thicknes of the 2mm and 5mm in length so tightly secure the top plate with the bottom plate 

   ![Top Faceplate Interlock Assembly](Images/bottom.png)
   ![Top Faceplate Interlock Assembly](Images/bottom1.png)


## Firmware
The current is prototype and not tested it will test and update in future then the hardware will me manufactured. Full end-to-end testing, feature integration, and fine-tuning will be completed once hardware production and assembly are finalized.
