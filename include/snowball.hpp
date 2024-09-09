template <typename ReturnType, typename ArgType>
class DistributeProject
{
public:
    // The user can use process() instead of directly calling distribute()
    // Marking the process() function as final to prevent overriding
    ReturnType process(ArgType task) final
    {
        // Instead of running distribute here, the logic for distributing the processes will be here
        return distribute(task);  // Calls the user-defined distribute function
    }
    
    // Virtual destructor
    virtual ~DistributeProject() {}




    // Pure virtual function that the user must implement
    // This is the user's main function where they will use process()
    virtual void main() = 0;

protected:

    // Protected pure virtual function that the user must implement
    // This is where the distributed calculations will be done
    virtual ReturnType distribute(ArgType task) = 0;
};