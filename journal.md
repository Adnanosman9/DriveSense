# DriveSense

<img width="1800" height="1200" alt="Drivesense_studio" src="https://github.com/user-attachments/assets/1a8a9143-469c-458d-b379-4ddb59d9506c" />


# Project Journal

## 19th December: Journal 1: The beginning

I have done many beginner and intermediate designs such as tamagochi, different types and shapes of Keyboards and a flight controller too. 


But in all of them, I used different kinds of modules. 

And I have never tried bare chips. 

So, I wanted to do something out of the box. 

I decided to make a Motor Driver but a basic motor driver was easy too. 

So, I choosed to make a motor driver with live telemetry. 

And, I named it DriveSense. 

## 19th December: Journal 2: The schematic

I started by importing the parts. 

I used the ESP32-C3 at this point to keep the board compact. 

I got the esp 32 c3 module from [SnapEDA](http://snapeda.com/)

<img width="327" height="257" alt="image" src="https://github.com/user-attachments/assets/8eb1c4b4-ca5f-47be-83dc-9a89b9a1b0b8" />


Then, I imported connectors for all the things I needed to connect externally. 

I used a INA219 combined with a shunt resistor to calculate the power pull. 

<img width="482" height="254" alt="image" src="https://github.com/user-attachments/assets/97ce3fa7-c20e-4a59-a810-f41e8bc1387b" />


Used an MP1584EN to convert the batter voltage to 5V

<img width="1002" height="378" alt="image" src="https://github.com/user-attachments/assets/150e01f8-70e8-4d18-a188-929678211811" />

For the motor Driver chip, I used TB6612FNG

<img width="644" height="627" alt="image" src="https://github.com/user-attachments/assets/ef339d60-8a91-4224-bfd4-d9572c0b85fc" />

Made 2 port (1 for display and 1 for UART)

But after making all these stuffs, I faced a problem, and it was shortage of enough pins in ESP32-C3. 

So, I moved to my favourite Raspberry Pi Pico. 

Connected all the pins to pico and deleted the previous ESP32-C3. 

<img width="521" height="589" alt="image" src="https://github.com/user-attachments/assets/86b516d2-7a69-443a-bc98-d2c95fbd301c" />


Used a thermistor with resistor as temp sensor. 

<img width="324" height="286" alt="image" src="https://github.com/user-attachments/assets/c943eacd-e9e2-4384-93a2-02465ac10af7" />

Made a status LED for config. 

Attached footprint to all of these components. 

Used a mechanical heatsink footprint to add a heatsink in the PCB

Arranged them properly and made boxes arounf them. Also named them properly to keep it easily understandable. 


### As per now, The schematic was done..

<img width="1187" height="768" alt="image" src="https://github.com/user-attachments/assets/48868e52-68ac-4cfb-91c4-81e279dd300f" />


Yaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa!!!!!!!!!!!!!

---

## 19th December: Journal 3: The fixes

As the schematic was done but I needed to do some changes. 

I had to fix some pull up resisotr and decoupling capacitors. 

I also labeled some resisotrs and capacitors with their values where these were neccessery. 

<img width="1003" height="492" alt="image" src="https://github.com/user-attachments/assets/a0097a16-72ae-4b65-bc61-1ab2f286d0a3" />


As I used 0805 package for all of these resistors and capacitors so not labeling all the cokponents with their values here was not neccessery. 

## 19th December: Journal 4: The PCB

The PCB was too messy and it had a lot of components

So wiring all of them at once was nearly impossible. 

So, I decided to route the components first with their connected components like resistors, capacitors and diodes etc. 

Then place them in the PCB border. 

I started from the buck converter. 

I tried to keep all the components as compact as possible. 

<img width="869" height="837" alt="image" src="https://github.com/user-attachments/assets/f16cc606-3468-4ff2-bdc1-a5c4af403189" />


## 19th December: Journal 5: The PCB placement 

After rounting all the components with their passive componnents, I placed all of them in the PCB. 

I added all the connector ports on the left border of the PCB for easier connectivity. 

And placed the Pico on the right side and put all other stuffs in the middle of the PCB

The flow is Something like 

Data --- > Port ---> Components ---> MCU

<img width="869" height="837" alt="image" src="https://github.com/user-attachments/assets/14e6d083-0d41-4c40-8b7f-fcce646c6f63" />


The wiring all them together with their connected pin of the Pico and each other was vey hard. 

As I tried to keep it a 2 layer PCB, the wiring was too hard. 

I used 0.5mm wiring for 5V current, 0.35 for 3V3 and 0.2 for data wires. 

My pico footprint had a Antena zone, but I deleted it cause I do not need to use wireless pico. 

<img width="432" height="818" alt="image" src="https://github.com/user-attachments/assets/e6a8df61-31c6-49bf-b3ec-eeed88ac089c" />

So, I will use pico non wireless version. 

After connecting components, connected all the connectors with their connected components and Pico. 


## 19th December: Journal 5: The PCB fixes

I had made some mistakes (basically I ignored thoose)

I had kept all the via size same while I changed the Track width. 

So, I had to fix size of the vias to match the wire track width. 

<img width="654" height="503" alt="image" src="https://github.com/user-attachments/assets/cecc0b49-3bb4-4a8d-9be2-95ee2198ec9f" />

Some part were left unconnected, connected them all with their connected parts. 

Some wires wire 0.2mm default size while it needs to be wider. So, I had to fix them too. 

And finding these issues in a compact PCB was too hard and time taking. 


## 19th December: Journal 5: DRC

As the PCB routing was done till now. 

It was time to check if all are ok. 

I poured GND copper layer on both Top and Bottom layer. 

I checked DRC and guess what, here was more than 50 errors. 

And basically there were only 2 kinds of errors 

* Minimum clearance violation
* Unconnected GND and thermal pads 

I fixed those problems one by one. 

At some points I had reroute some tracks to not overlap any other pins. 

I had to move some vias and tracks to remove all the clearance violation errors. 

After the celarance violation, I tried to remove all the unconnected GND and thermal pad errors. 

I dropped some vias connected to GND. And this cleared many errors

But here were still 2 erros. 

Too much wiring had divided GND zoned in different parts. So I had to connect those with wires.

After all I got 0 errors in DRC

<img width="781" height="605" alt="image" src="https://github.com/user-attachments/assets/57c91e50-5b95-4912-b1a8-57f5d72e9724" />

 ### This now PCB is done. 

---

## 19th December: Journal 6: Reuse

As the PCB was done, I decided to make it reusable cause it is a motor driver and it will not be used alone. 

So, I started making it a symbol and a footprint. 

This was my first time building a symbol and footprint myself. 

After struggling a bit finally I did it. 

I made the footrpint with 22 connection point, same as in the PCB

<img width="683" height="667" alt="image" src="https://github.com/user-attachments/assets/6f558577-b49a-4820-8505-2d22dea563f0" />

Also make a 22 pin Kicad symbol. 

<img width="1276" height="840" alt="image" src="https://github.com/user-attachments/assets/ab672ad3-37f4-4125-92d7-8ba0c71cc402" />

### Now you can use it too.........


---

## 19th December: Journal 7: Render

Recently I discovered how cool it looks to render a PCB in Blender. 

It literally looks crazy. So, I tried to do it myself too. 

I found out it requires a plugin called PCB3Blender. 

I tried to download it from Kicad plugin manager. But the plugin was unavailable for Kicad 10.0 version. 

SO I had to manually install it from Github. 

Installation is too simple. 

Just download the latest release exporter from [Github](https://github.com/30350n/pcb2blender/releases/tag/v2.17.5-k9.0-b5.1)

<img width="1317" height="896" alt="image" src="https://github.com/user-attachments/assets/ac5d1bab-b307-481b-b0e2-35a09707aa07" />

On the Kicad plugin manager tab install it from the file. 

Also I set up the importer in Blender.

I needed uninstall my blender and reinstall a older version cause the latest on does not support it. 

I was new in blender. So, I did not know anything I am doing. 

Still I made a simple blender render and it was looking not bad (It was bad, I am just not insulting myself...........)

<img width="1130" height="628" alt="Screenshot 2026-12-25 012212" src="https://github.com/user-attachments/assets/fc147a04-72ff-467a-a1e3-4d672a5579ac" />


Later, I tried to make it look cool. But I could not as I am not a good 3d model designer. 

Then, I did manage to do a render image via MCP server. 

I connected my Blender to Opencode via Blender MCP and made a simple visual. 

It looks good tho. 

<img width="1920" height="1080" alt="Drivesense_desklab" src="https://github.com/user-attachments/assets/234c592d-1c80-4101-bd09-2e9eaaa578ef" />

<img width="1920" height="1080" alt="Drivesense_labdemo" src="https://github.com/user-attachments/assets/0017b846-98e3-43d9-9ab2-ed1332cd4a6d" />

### Till now the designing process is done. 

## 19th December: Journal 8: The firmare and Doc

The firmware is made using Google. 

I did not write it myself cause I am not a good coder to work without pysical parts. 

And the coding part is not a tracked time as it was built outside any code editor and it is not recorded on lapse. 

So, the tracked time is my actual building time, AI coding is not included here. 

## 19th December: Journal 9: Docs and setup 

As everything was doen, So, I just exported all the required files from Kicad.

Arranged them properly in different folder. 

Wrote BOM, Readme and the journal of the building journey. 

The journey was great. 

Learned a new few things. Tried new things and these made me better at some cases. 

Overall, the building journey was great. 

