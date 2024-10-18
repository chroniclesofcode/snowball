# snowball
A distributed volunteer-compute system.

Features:
- Simple class template to implement
- Simple functions provided to serialise/deserialise messages
- Can be multithreaded - project manager has full control over their design
- Task registry system to register tasks volunteers will compute
- Google Protobuf to design data structures/messages required
- Distribute functions provide futures to obtain volunteer-computed messages
- Separate queues for processing messages out/in
- Exponential backoff for SPSC queues (lock-free) waiting on messages