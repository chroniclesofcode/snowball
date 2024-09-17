BRAINSTORM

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
- we need a protocol to send arguments as well, INCLUDING VECTORS
- be careful about templates, we want to make it as free as possible for the user

roadmap ->
implement such that
- client have to download the program (e.g. github)
- client will get sent a compiled executable
- client will get sent exec within a virtual environment

from insider:
- game -> project
- market is actually the implemented main compute (where everything is combined)
- client is actually the volunteer, when it receives a message, it will do a certain computation and send it back