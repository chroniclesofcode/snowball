BRAINSTORM

Protocols required:
- Task1, Task2 ... Task20
-> when a user receives these protocols, they will always receive a sequence number (ID) and some predetermined
data by the project manager. They will perform calculations on this data, and send it back to the project manager
via the SAME task. When the project manager receives it, they will receive a sequence number, and the results.
- the PM will create a template with the data to be sent and receive via 20 functions called process_t1 .. process_t20.
- The client will need to also have a distribute_project initialised so they can run these functions for the
project manager. In essence, clients are event-based and will perform actions based on input, that's it.
- A dilemma is how to return multiple things? Currently, a message can either contain many static data e.g.
fixed number of ints, or one dynamically sized data structure, but it cannot contain multiple dynamic-data structures -> we need a protocol for this, because it's TECHNICALLY feasible.

Do we need a class called Task and they inherit from it? Maybe it is possible - they need to put their
task in a POOL of tasks which is shared between client and server, so when client receives a string protocl
e.g. protocl: ProcessTask, string: task1, it will go through the list of tasks, find the one with
id: task1, and execute the function in it? My question is: is this slower? is it more cumbersome? is it even
POSSIBLE? to do: investigate the template method for the functions. Investigate how to package all the info
in the network ideally by the code, and not force the user to package and unbox.

also-> how do we know who did the task1 and which task1 sent back is corresponding to? each task
will need a SEQUENCE number that only the server knows - and this is how it communicates.
Also, ideally -> callTask returns a future for async processing.

use google protobuf to create dynamic structures - make the user create these themselves and use it? i dont like
making the manager have to use tech other than cpp, but it might be a necessary evil. or we can create a template for them, but it
is less flexible. they will package their stuff and we'll ship it over the network for them.

to contemplate: do we have protocols for task1, task2 etc or do we let the user create a bunch of different tasks, and add them to a vector.
then when we request a task, we request a string and a priority, then we will search our map of functions for that function, execute and send it
back with the same sequence number? both work and have pros and cons. surprisingly, the fixed protocol
may be a bit faster! Investigate if you can use CRTP as well

how do sequences happen? you will send out a task to someone which is encapsulated in a promise. your main thread will just loop, waiting for
receptions. when the task returns back, it will loop through a vector of promises and fulfil them! so the user can write code
using futures for the data. that probaaably works best- but will need to investigate pros and cons.

Plan:
- create a C++ client server which can send messages
- these messages also need a protocol to determine whether it is computed data or not, and in what format we receive it
- divise a way to split a really easy task for double compute e.g. matrix mult? pi computation?
- (should the server also do computation as well? probably not)
- we want to get the clients to process this in a multithreaded way (perhaps somehow detect how many threads in use)
- make sure the server can also reconstruct these elements
- test with multiple machines and benchmark
- make some sort of API template that people can use
- make a GUI
- add in authentication,etc
- create utility for user to OUTPUT their results -> this should be collated in a file, perhaps.

POSSIBLE ISSUES / FEATURES WANTED:
Heartbeat Mechanisms: Regular signals from volunteer nodes help monitor their status and detect failures promptly.
Consensus Algorithms: Algorithms like Paxos or Raft ensure that distributed components agree on certain values or states, which is crucial for maintaining consistency across the system.
Redundancy: Implementing redundant computations ensures that if a volunteer node fails, the task can be reassigned without losing progress.
Elastic Resource Management: Dynamically allocate resources based on current demand and node availability.
Priority Queues: Manage tasks with different priorities, ensuring critical computations are handled promptly.
-> they get like 20 free functions to use, AND each one, you're allowed to specify priority
-> e.g. if you need a certain part processed, the volunteer will prioritise it -> this will happen in 'market'
Logging and Auditing: Keep detailed logs for troubleshooting, performance analysis, and security audits.
Incentive Structures: Consider how to motivate volunteers to contribute their resources, possibly through gamification or recognition systems.

C++ with boost.asio

Server: Manages tasks, distributes work units, collects results, and handles user accounts.
Client: Runs on volunteer computers, processes work units, and returns results to the server.
Communication Protocol: Ensures secure and efficient communication between the server and clients.

User Management: Registration, authentication, profile management.
Task Management: Create, store, and manage computational tasks.
Work Unit Distribution: Mechanism to split tasks into smaller work units and distribute them to clients.
Result Collection: Receive and validate results from clients.
Data Storage: Use a database to store user data, tasks, work units, and results.
Monitoring and Logging: Keep track of server performance and logs for debugging

CLIENT:
User Interface: Simple UI for user interaction (start/stop computations, view progress).
Task Handling: Mechanism to fetch work units from the server.
Computation Engine: Actual code to perform the computational tasks.
Result Submission: Send computed results back to the server.
Error Handling: Manage errors and retries in case of failed computations or communication issues.
Multithreading/Concurrency: Utilize multi-core processors effectively.

SERVER:
Task Scheduling: Implement a scheduler to manage task distribution efficiently.

Communication Protocol
REST API: Design endpoints for client-server communication (e.g., /get-task, /submit-result).
Security: Implement HTTPS for secure data transmission. Use authentication tokens or API keys to ensure secure access.
Data Serialization: Use JSON or XML for data interchange between client and server.

Need to somehow create functionality for people to submit their own problems to be solve - will also need a UI
for a selection screen. Not sure how it's going to be achieved - probably some sort of C++ visual
framework

USAGE:
For someone to submit their own problems to solve, they would need to set up their own project.
A project is essentially a set of programs which the user needs to code.
A project would typically contain at minimum two programs, one for the project manager to run, and one for the
volunteers to run.
The idea is for the manager to run the main program which delegates the parts of the program and puts the results 
together and the volunteers to run a seperate program which will return the results of their part of the project.

THINGS TO CONSIDER:
Compatability - certain programs may not run as well on other operating systems.
Running other programs - for it to work, other computers need to execute other peoples code.
Safety - the code needs to be run in a virtual environment on other peoples computer to ensure the code does not
do anything malicious and clients do not interfere with the program/calculations.


FUNCTION:
Main project - a program which compiles all the data it gets from the volunteer computations
Client program - a program which the volunteers run with given arguemnts and returns it to the main project to compute
Distribute Function - a function which the main project can run, and using it sends a request for a client to run the
client program with particular arguments.

Things to consider about functions:
- How many different distributes can we have? e.g. receive task and compute -> because there's a thousand
different steps we actually want the people to do -> you may even want volunteers to do the data combining
so what happens: you have opcodes (we'll make a class), we'll support up to 20 opcodes you can implement
as you see fit
you will send msg over network -> opcode -> receive opcode -> send message back to the user
- we need a protocol to send arguments as well, INCLUDING VECTORS (may need to be custom)
- be careful about templates, we want to make it as free as possible for the user

roadmap ->
implement such that
- client have to download the program (e.g. github)
- client will get sent a compiled executable
- client will get sent exec within a virtual environment
- project manager will need to write their program, using the functions provided
- functions provided will already be implemented and includes functions that are similar to multithreading
- is it possible to implement automatic multithreading i.e the PM only needs to implement a singlethread process?

from insider:
- game -> project
- market is actually the implemented main compute (where everything is combined)
- client is actually the volunteer, when it receives a message, it will do a certain computation and send it back
- instantiating market is instantiating DistributeProject class
- running the process function will send a message to the server with the given parameters for the function
- most things will happen inside of market/DistributeProject

WHAT SHOULD HAPPEN:
- project manager will import the snowball library into their project
- project manager will create class called DistributeProject 
- project manager will implement a volunteer compute project such as a prime number search
- project manager will implement this using the virtual main and (1 or more) distribute function
- project manager will implement this such that it uses the benefits of volunteer computing (like multithreading)
    - there will be helper functions similar to multithreading functions available to the project manager
    - the main function will use the distribute functions and wait for a response similar to multithreading
- project manager will publish this project onto github such that others can pull and volunteer
    - the main function will not be available to the volunteers

- volunteers will pull this project and run it
    - this will start up a loop on their own computer where they wait for a message
    - a message will contain the following:
        - what function they are using
        - function arguments
    - because the volunteers already have the function, they will simply run the function with the provided arguments
    - after processing the message and running the function, the volunteer client will send back the results and wait

- project manager will run their program, with DistributeProject fully built
    - this will start up a server, and the server will run the main function that the project manager built
    - in running this main function, it will also utilise the distribute/process functions
    - all the distribute functions are wrapped and work as follows:
        - it will receive arguments and which function to use
        - the arguments will match the function they are trying to use (use template programming)
        - the server will get this message and package it up to send
        - the server will find someone to send this message to
        - if the server finds a volunteer, it will send it to the volunteer for them to process and listen for a message back
        - if the server gets a message back, it will unpack the message back (the messsage should include results for the computation)
        - the distribute function will get this unpacked message and return it to the waiting main function (return types should match)
    - the server will continue to run this main function until it reaches its end, in which case it will terminate
    - the server will return the results of the main function to the project manager