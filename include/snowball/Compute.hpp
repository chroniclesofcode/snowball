class Compute {
public:
    Compute() {}
    ~Compute() {}

    // This function sends task1 to any person who is waiting to receive work
    // Going to need some sort of worker pool?
    // It will also parse the arguments and format it to send it over to the
    // volunteer
    // So the in the combine function, they will be using calltask1 primarily
    // doesn't actually run task1(), it tells a volunteer to.
    void callTask1() {
    }

    // Volunteer will also have instance of compute, and they will runTask1
    // when called, and send it back. task1 is called in here.
    void runTask1() {

    }

    // Not void, it has to return whatever -> going to have to work it out via
    // templates
    virtual void task1() = 0;

    // where the data is combined
    void main() {}
private:
};