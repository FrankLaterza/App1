# Application 1: Intro to Real-Time Blinking (Tasks and Setup)
Frank Laterza Q&A

## General Questions

Q1. Vary Priorities: Change the print task's priority to 2 (higher than blink's 1). 
With such short tasks and delays, you may not notice a big difference, but in principle
the print task would preempt the blink task if it were ready. Given both tasks spend 
most time sleeping, the effect is minimal. In later projects with CPU-bound tasks, 
priority will matter more. Does anything happen to the LED if you increase the delay
within the print task? What if you increase the number of characters printed?

A1. printf takes time. under the hood the esp32 printf function loads your string into a 
buffer and sends off your output one byte at a time to some uart driver. but this task
is blocking so the rtos won't be able to perform any tasks until this is done. increasing
the characters can hog cpu cycles and result in poor performance.

Q2. Increase Load: Remove the vTaskDelay in the print task (making it a tight loop 
printing continuously). Be careful - this will flood the console. But it illustrates
a point: if one task never yields, it can starve the other. In this case, the LED might 
stop blinking on schedule because the print task hogs the CPU. This is a starvation
scenario, leading into Project 2. If you try this, reset it back after observing a few
lines, to avoid crashing your serial output. Describe the behavior you observed.

A2. the resulting behavior is just as we expected. the cpu never lets up on that task and
keeps running while not letting any other task run...

Q3. Thematic Customization: If you chose the space context, perhaps change the printed
message to “Telemetry OK” or similar. In healthcare, print a pseudo heart rate. In
security, print sensor status.  assume you were a developer of one of these 
applications - might there be some considerations that you would want to take into
consideration in how verbose (or not) you want your messages to be? additionally, 
explain why this system benefits from having correct functionality at predictable times.

A3. in systems i've developed before i try to run as light as possible. it all depends
on what the required data rate is. for example we may need to gather a telemetry packet
once a second, but the data itself may be sampled with 10hz. all depends. personally
i like to create a hierarchy of printouts. meaning we have info, warning, and error
macros that write different logs and printouts across the system.

## Real-Time Concept Check:

Q4. Identify/Verify the period of each task; you can try to do this via the simulator, 
or perhaps by printing data to the console, or connect the outputs to the logic analyzer.
a. Describe how you measure the periods:
b. LED blink task period:
c. Print task period:

A4a. i used `(x / portTICK_PERIOD_MS)` to calculate the period. this is based on a ratio 
for ticks per millisecond that i can use to calculate period, based on the rtos tick speed.

A4b. i used 200ms. this one i don't really measure. just a hail mary. happens when it happens.

A4c. as you see in my code i grabbed the tick time and can count how many have passed 
since the last activation.
because we used vTaskDelay, these periods are maintained fairly accurately. in a hard 
real-time requirement, missing a period (e.g., led not toggling on time) might be a 
system failure.

Q5. Did our system tasks meet the timing requirements?
yes

How do you know?
i can see the led blinking so the pinout is correct and the rtos is running.

How did you verify it?
i print out the time based on the `xTaskGetTickCount`. the time is correct.

Q6. If the LED task had been written in a single-loop with the print (see baseline 
super-loop code), you might have seen the LED timing disturbed by printing (especially 
if printing took variable time).
did you try running the code?
at first i put the led code in the main loop just to test the rtos, vtaskdelay, and my wiring.
can you cause the led to miss its timing requirements?
i mean it would be pretty hard using the rtos, unless you just bombarded the cpu with too 
much stuff to do.
if yes, how?
i would probably just make way too many tasks. and have them all running with high vtaskdelay.
if no, what did you try?
if you write bad code you can mess it up pretty bad. i know this is possible because, i've
spoken to engineers whose entire jobs are to solve this problem.

Q7. Do you agree or disagree: By using multitasking, we were able to achieve timing
determinism for the LED blink. why or why not?
absolutely. utilizing an rtos is a perfect way to take your programs to the next level.
allowing the user to run multiple tasks and switch between them like a real os is a 
great approach. as long as you approach the problem carefully and make sure your timing
is tight, i agree multitasking is the way to go.
