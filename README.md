# fallc
This is a simple speed and time to fall simulator working in a single function.
Altough it is (currently) fine-tuned for Earth's parameters it should be really easy to modify this for other celestial bodies.

# Usage
Order of argv parameters:
`fallc [height] [mass] [drag coefficient] [frontal area]`
For example:

`fallc 1000 56 1 1.72`

...will result in:  
The time to fall is: 45 second(s).  
The final velocity is: 23m/s.  
Which is equivalent to: 82 kilometers per hour.  
Theoretical terminal velocity: 23 m/s.  

# TODO
- Add formulas for horizontal velocity computations
- Currently you have to strictly position your arguments for correct results, this will be changed to flags.
- With option flags, a simpler approach than modifying the source code in order to test different planetary parameters will be added, but still defaulting to Earth's.
- Raylib frontend... maybe.
