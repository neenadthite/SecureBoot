# SecureBoot
The script generatehash.py is used to create the signed image of application.<br>
Since the applicaiton address of STM32F411E series starts from 0x8008000, please flash the generated signed image at this location.<br>
And the Bootloader image at 0x8000000 location. The same is mentioned in the linker file. <br>
