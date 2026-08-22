# SecureBoot
The script generatehash.py is used to create the signed image of application.<br>
Since the applicaiton address of STM32F411E series starts from 0x8008000, please flash the generated signed image at this location.<br>
And the Bootloader image at 0x8000000 location. The same is mentioned in the linker file. <br>

The Miconcontroller address space is as follows: First bootloader then the Application Image header and then the Application.
The signed image consists application header and the Application can be generated using a python script. 
The application header contains SHA of the application. The bootloader calculates the SHA of the application and matches it with the SHA present in the Image Header.
If the SHA matches with that of  then the Bootloader jumps to application otherwise it remains in the Bootloader. 

