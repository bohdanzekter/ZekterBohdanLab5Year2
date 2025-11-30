#include <iostream>
#include <thread>
#include <future>
#include <syncstream>
#include <string>
#include <chrono>

void perform_task(const std::string& name, int duration_sec)
{
    std::this_thread::sleep_for(std::chrono::seconds(duration_sec));
    std::osyncstream(std::cout) << name << " (" << duration_sec << "s)" << std::endl;
}

void slow(const std::string& name) 
{ 
    perform_task(name, 7); 
}
void quick(const std::string& name) 
{ 
    perform_task(name, 1); 
}

void work()
{
    std::cout << "Work started." << std::endl;
    auto start = std::chrono::steady_clock::now();
    std::promise<void> a2_done_prom, c1_done_prom;
    std::shared_future<void> a2_done = a2_done_prom.get_future();
    std::shared_future<void> c1_done = c1_done_prom.get_future();

    auto t1 = std::async(std::launch::async, [a2_done, c1_done] {
        slow("A1");

        a2_done.wait();
        quick("B");

        c1_done.wait();
        quick("D1");
        });

   
    auto t2 = std::async(std::launch::async, [] {
        slow("C2");
        quick("D2");
        });

    quick("A2");
    a2_done_prom.set_value();

    quick("C1");
    c1_done_prom.set_value();

    t1.get();
    t2.get();

    auto end = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(end - start).count();

    std::osyncstream(std::cout) << "\nTime elapsed: " << elapsed << " s\n" << "Work is done!\n";
}

int main()
{
    work();
    return 0;
}