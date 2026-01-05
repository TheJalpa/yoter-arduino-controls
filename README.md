# Climate Control - Arduino based

The purpose of this was to create an open source climate control for people who have vehicles
which utilize oldschool types of controls where the amperage/current run through the switch instead
of being properly actuated through relays.

Understand that all instructions here are at your own risk.  I take no responsibility for you deciding to rewire your vehicle
or make your own controller or setup.  Wiring can be dangerous if you do not know what you are doing and you should read up on 
these components if you do not fully understand this.

Utilizing switches with smaller contacts will eventually, with time, lead to heat, buildup, loss of continuity
and eventually, failure.

This will require you to utilize some flyback diodes in your wiring as I found that the extra spikes from the
standard relays were a bit too much and would cause the arduino to randomly have erratic behavior.

However, this allows you to create your own buttons to control it.  In my case I utilized one of the console spots
where I had no switches, just a blockoff, and made a 3d print that fit there.

Installing it required:

* 3d printing the housing
* 3d printing the mounts
* wiring the arduino
* programming the arduino
* rewiring the main harness connector where the switch goes
* finding places to mount it

In my case with my '95 22re 4runner, I mounted various bits throughout my 4runner.

The primary relay board I mounted behind the dash with a voltage and ground block mounted to a 3d printed
cubby holder that goes below the stereo.  This had mounting spots for the voltage block and allowed me to store
the oem one somewhere else in case I ever changed my mind to revert.

The controller and arduino box I mounted under the center console and in an area under the carpet under the driver seat.
This allowed me to utilize a smaller wiring footprint that didn't have wires all over.

For the arduino wiring I actually used some cat6 cables as for microcontrollers you don't need tons of voltage.

## Parts needed

* 5v power suply (I used a 12v to 5v converter in my vehicle)
* Arduino nano
* flyback diodes (I used FR207)
* 5 relay modules, 5v, single channel, high or low level trigger (or 4 if you don't need all 5 buttons)
* Some bread board for soldering
* SPST relays of your choice
* Soldering skills
* Some wire (I used cat5 cable as my harness)
* Buttons of your choice (momentary style)

Now, how you want to wire the relays is going to depend on your vehicle, assuming you aren't necessarily using this for the one I installed mine on.

However, here are the steps I took:

* I used a 12v wire that was on when the ignition was on for my power supply.  Essentially permanently wiring my 12v to 5v power converter into my vehicle.  You should use a fused circuit for this.  Arduinos don't use much power, but you should still make sure you protect stuff.
* I 3d printed the housing for the arduino and inserted the arduino in there, wiring the cat5 cable into the breadboard for it.
* I then 3d printed the button panel and wired a separate piece of breadboard and 3d printed the housing for that, also utilizing cat5 cable to go to it.  Now, if you want quick disconnects, the easy way to do this is to use cat5 end connectors that you'd use for something like a cat5 or 6 outlet.  Not a punchdown but one of the actually inserts for cable to cable outlets with end connectors.  Quick to disconnect, quick to replace.  Note, you'll need cat5 crimpers if you go this route and ends and cable.
* With the arduino i then flashed my code to it using INO studio
* For the relay panel I also utilized my cat5 cable for each of these per the diagram I created in fritzing.
* For the supply for the relays, I used a relay (the first relay) to power the main 12v power to the rest of the relay board, thus allowing each individual digital relay to control the individual spst relays.  Without this, there is always 12v going through the circuit, and in some circumstances may be possible the blower is just on at all times.  This ensures there is no possible way for there to be power to them.
* From here, I then wired each relay into the fan speed to bridge each part of the circuit to simulate my internal switch.

According to my notes this looked like:

The far left pin is 12v
The 3 tracks in the middle were low, medium, and high
The far right pin was 12v

When the switch was moved, it bridged the tracks for the left, far right, and then middle tracks control the speed.  
To replicate this, I ensured that when the car was turned on, the relay that controled the 12v supply to the digital relay board supplied and switched it on.
A separate 12v wire, the supply wire coming from the stock harness, was wired into a bus bar, which I attached to the back of the 3d printed cubby replacement.  
This allowed a protected, hidden area for the wires to supply the relays with power.
From here, the supply from the bus bar went to each individual SPST, and the according power wire from the SPST went back into the harness for that speed.

From here, the buttons on the arduino switch to the specific spst relay you want, controlling the speeds.  Separately, if you decided, you could add some code to control the switches in other ways, or even use them for accessories.  Keep in mind you'll need to change the code to do so to not "turn everything else" when a button is pressed if you want the behavior to change.  Perhaps a "press on, press off" type behavior.