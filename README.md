My first mini project,WALLAVOIDER,to learn the basics of ros2


# My Learning Journey
I started by reading the **ROS 2 Lyrical** documentation on core concepts like Nodes and Topics. 
Since reading alone made little sense, I decided  to build this mini-project to learn them in practice.

First, I explored how publishers and subscribers share data via topics. 
My main task was building a central controller node that acts as both a **publisher and a subscriber**: it reads the turtle's live position, processes it, and sends velocity commands back to the command topic. 
Once I aced that part, I made the turtle move randomly using C++'s `<random>` library.

However, I noticed that `turtlesim_node`  publishes around 60 poses per second. 
Because that rate was so fast, my controller node was generating new random velocities way too rapidly. 
To fix this, I used the C++ `<chrono>` library to introduce controlled time intervals for generating both linear and angular velocity commands. 

Finally, I added boundary logic so that whenever the turtle hits a wall, it  turns cleanly according to the angle it is facing relative to that wall. 
I then wrapped the entire system into a single Python launch file so everything starts together.
  
## video




https://github.com/user-attachments/assets/a342ec4d-302e-4bc7-a840-7ea9e1594695
## Improvements:
 I need to optimize the code,it has soo  many if and else statements.

## references:
- [ROS 2 Lyrical Documentation](https://docs.ros.org/en/lyrical/) — Official guides for Nodes, Topics, Publishers/Subscribers, and Launch files.
- [C++ `<random>` Reference (W3Schools)](https://www.w3schools.com/cpp/cpp_ref_random.asp) — Used for generating randomized linear and angular velocities.
- [C++ `<chrono>` Reference (cppreference)](https://en.cppreference.com/w/cpp/chrono) — Used for time-based velocity command intervals.

