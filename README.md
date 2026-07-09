# Tabletop-Wall-Eve
Here are the codes of wall-e. motor_final is the code for the esp that will control the motors. servo commands are also added here. 
If we want we can control the servos from the motor control esp as well. In order to do that we just have to connect the signal pin of servos and voila!
The peripherals.ino file consists of an inaguration of light sleep. The robot was going to sleep but was failing to wake up by UART. It also has a 10 second wake up timer system. 
peripheral_no_sleep_final.ino is the code that we uploaded to the head esp when we were demonstrating the project. 
There are cpp and header file for each of the libraries that we have made. 
hummingbird tool is required to upload the Wall-E_voice.bin into the ai thinker's vc-02 module
Wall-E_voice.bin is generated using ai-thinker's website.
