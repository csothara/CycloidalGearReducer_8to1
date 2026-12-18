# CycloidalGearReducer_8to1
<img width="400" height="290" alt="PID_noload2" src="https://github.com/user-attachments/assets/a65373db-8f0d-4431-b2f3-c23fc0538e89" />
<img width="220" height="270" alt="result1" src="https://github.com/user-attachments/assets/1930c2a0-2e14-4237-b3ba-6ba30a3a3759" />
<img width="200" height="290" alt="crosssection_analysis1" src="https://github.com/user-attachments/assets/fec642ca-fcb9-4151-b8bf-c405d7d7a971" />

A personal project consisting in developing a cycloidal 8 to 1 reducer compatible with a NEMA17 stepper motor (42shdc3025-24b) with a D-shaft.
This follows directly my previous project of a robotic arm articulated by servo motors after noting the flaws, design and servos limitations (extreme lateral play and backlash, bad repeatability etc).

Steppers can't generate a high torque, at least not in this context of building a robotic arm, so I need some gear reduction system to multiply the initial rated torque of 0.32Nm while being compact, having no backlash, high precision and being shock resistant.
I therefore chose the cycloidal type of reducers with a 8 to 1 reduction ratio, which, if well-designed enough, satisfies all my requirements and would give a rated torque of 2.56Nm.
I also have to track the orientation of the output shaft with a magnetic encoder (AS5600) and communicate this angle to a PID closed loop control. 

In this project, I learned how to use Autodesk Fusion CAD because I don't want to use Blender (which I used to build the servo robot arm)

<img width="250" height="350" alt="crosssection_analysis1" src="https://github.com/user-attachments/assets/fec642ca-fcb9-4151-b8bf-c405d7d7a971" />

<img width="300" height="300" alt="crosssection_analysis2" src="https://github.com/user-attachments/assets/c9d79fe0-d3b4-4865-acd6-a4dbcc3a5c90" />

<img width="150" height="150" alt="encoder" src="https://github.com/user-attachments/assets/1d26367a-e8bd-4a8f-a156-105c359360ce" />

green is the input, blue is the stator, yellow is the gears, red is the output shaft, white rectangle is the magnet, solid dark green hanging is the encoder

Sources of materials that helped me a lot:
www.youtube.com/watch?v=dv2URKU5YNU //most useful video for me for understanding cycloidal reducers
www.youtube.com/watch?v=stGwlJ-GMCY
youtu.be/OsS9-FzKN6s?si=D96ZwXOTy2uzee3U
www.youtube.com/watch?v=VbAhkESCRFM //what taught me almost everything i needed for using Fusion CAD
youtu.be/jQ6LQBFZXmU?si=3ZcaHU4sGydaDMxd

Parts list:
26x 693ZZ Bearing                 www.amazon.fr/dp/B0FP4ZW9JP
2x 6702-2RS Bearing               www.amazon.fr/dp/B0GL6KSBSH
2x 6807-2RS                       www.amazon.fr/dp/B09HX12WTC
M3 Screws and Nuts                www.amazon.fr/dp/B0B3MGZ7T2 www.amazon.fr/dp/B0DPWZ53X4
AS5600 Magnetic Encoder           fr.aliexpress.com/item/1005009026945907.html
ESP32-S3 Microcontroller          fr.aliexpress.com/item/1005008845049090.html
TMC2209 V2.0 Stepper Motor Driver fr.aliexpress.com/item/1005010646278731.html
100µF Capacitor
some wires

The most difficult part for me in this project was to think about a step by step assembly process while making it compact and making every parts fit snuggly which led me to do a lot of iterations in certain models, even order an urgent express delivery for new parts, for example I realized very late that I needed much bigger bearings 6807-2RS because I did not think about needing a bigger output shaft with enough space for multiple screws to bear load, this adjustment rendered my gearbox to be too thick for my 20mm M3 screws which led to another express delivery of longer M3 screws, caliper broke etc

My experience of 3D modelling on Blender I gathered from the first lockdown translated really well to Fusion. The parametric curve maths logic of FUsion made it so much easier for me to keep track of all the dimensions otherwise impossible or very frustrating on Blender which uses a polygon mesh logic. This project took me 4 weeks to develop which would have taken months on Blender (the servo robot arm took me over 6 months).

Testing results:
1° of play but sturdy and precise
Kp = 150.0;  Ki = 5.0;  Kd = 10.0;

<img width="512" height="300" alt="image" src="https://github.com/user-attachments/assets/1094e41a-74ed-4cd4-a450-fe19fabad559" />

No load, from O°(down), then 90°(horizontal) then 180°(up), 8s of delay between command changes,
~1s of response time. 


<img width="512" height="300" alt="image" src="https://github.com/user-attachments/assets/35fc7fde-bbb3-4759-8152-c92e2d6c159a" />
Load of 1.2kg 13cm (torque of 1.56Nm) from the rotation center, from O°(down), then 90°(horizontal) then 180°(up), 8s of delay between command changes
Struggles to raise the load to 90°

Increasing the load to 1.3kg (torque of 1.69Nm) renders the reduction system unable to lift the load to 90°.

Knowing that the rated torque of the stepper motor (42shdc3025-24b) is 0.32Nm, the reduction system efficiency is 1.56/(0.32*8)=0.66=>66%.
I could improve by adjusting tolerances on contact areas, I feel significant resistance/friction when backdriving it.
