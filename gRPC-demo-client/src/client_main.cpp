#include <grpcpp/grpcpp.h>

#include <chrono>
#include <cstdint>
#include <iostream>
#include <memory>
#include <random>
#include <string>
#include <thread>

#include "sum.grpc.pb.h"

int main(int argc, char** argv) {
  const std::string server_addr = (argc > 1) ? argv[1] : "127.0.0.1:50051";
  const int interval_ms = (argc > 2) ? std::max(0, std::stoi(argv[2])) : 1500;

  auto channel = grpc::CreateChannel(server_addr, grpc::InsecureChannelCredentials());
  auto stub = sumdemo::SumService::NewStub(channel);

  std::mt19937_64 rng(std::random_device{}());
  std::uniform_int_distribution<int64_t> dist(1, 100);

  while (true) { // keep sending problems indefinitely
    sumdemo::SumProblem problem;
    // choose random addends for the problem
    problem.set_lhs(dist(rng));
    problem.set_rhs(dist(rng));

    grpc::ClientContext context;
    sumdemo::SumAnswer answer;
    grpc::Status status = stub->GetSum(&context, problem, &answer);
    if (!status.ok()) {
      std::cerr << "GetSum RPC failed: " << status.error_message() << std::endl;
      return 1;
    }

    std::cout << "Sent SumProblem lhs=" << problem.lhs() << " rhs=" << problem.rhs()
              << " -> SumAnswer result=" << answer.result() << std::endl;

    std::this_thread::sleep_for(std::chrono::milliseconds(interval_ms));
  }
}
