#include <grpcpp/grpcpp.h>

#include <chrono>
#include <cstdint>
#include <iostream>
#include <memory>
#include <mutex>
#include <random>
#include <string>
#include <thread>
#include <unordered_map>

#include "sum.grpc.pb.h"

class SumServiceImpl final : public sumdemo::SumService::Service {
 public:
  grpc::Status SubscribeProblems(grpc::ServerContext* /*context*/,
                                 const sumdemo::SubscriptionRequest* request,
                                 grpc::ServerWriter<sumdemo::SumProblem>* writer) override {
    std::cout << "Client subscribed: " << request->client_name() << std::endl;

    std::mt19937_64 rng(std::random_device{}());
    std::uniform_int_distribution<int64_t> dist(1, 100);

    constexpr int kProblemCount = 10;
    for (int i = 1; i <= kProblemCount; ++i) {
      sumdemo::SumProblem problem;
      problem.set_id(i);
      problem.set_lhs(dist(rng));
      problem.set_rhs(dist(rng));

      {
        std::lock_guard<std::mutex> lock(mu_);
        expected_answers_[i] = problem.lhs() + problem.rhs();
      }

      std::cout << "Sending SumProblem id=" << problem.id() << " lhs=" << problem.lhs()
                << " rhs=" << problem.rhs() << std::endl;

      if (!writer->Write(problem)) {
        std::cout << "Stream closed by client." << std::endl;
        break;
      }

      std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }

    return grpc::Status::OK;
  }

  grpc::Status SubmitAnswer(grpc::ServerContext* /*context*/, const sumdemo::SumAnswer* answer,
                            sumdemo::Ack* ack) override {
    std::lock_guard<std::mutex> lock(mu_);

    const auto it = expected_answers_.find(answer->problem_id());
    if (it == expected_answers_.end()) {
      ack->set_ok(false);
      ack->set_message("Unknown problem_id: " + std::to_string(answer->problem_id()));
      return grpc::Status::OK;
    }

    const bool correct = (it->second == answer->result());
    if (correct) {
      ack->set_ok(true);
      ack->set_message("Correct answer for problem_id=" + std::to_string(answer->problem_id()));
    } else {
      ack->set_ok(false);
      ack->set_message("Incorrect answer for problem_id=" + std::to_string(answer->problem_id()) +
                       " expected=" + std::to_string(it->second) +
                       " got=" + std::to_string(answer->result()));
    }

    std::cout << "Received SumAnswer problem_id=" << answer->problem_id()
              << " result=" << answer->result() << " => " << ack->message() << std::endl;

    return grpc::Status::OK;
  }

 private:
  std::mutex mu_;
  std::unordered_map<int, int64_t> expected_answers_;
};

int main(int argc, char** argv) {
  const std::string listen_addr = (argc > 1) ? argv[1] : "0.0.0.0:50051";

  SumServiceImpl service;
  grpc::ServerBuilder builder;
  builder.AddListeningPort(listen_addr, grpc::InsecureServerCredentials());
  builder.RegisterService(&service);

  std::unique_ptr<grpc::Server> server(builder.BuildAndStart());
  if (!server) {
    std::cerr << "Failed to start server on " << listen_addr << std::endl;
    return 1;
  }

  std::cout << "gRPC demo server listening on " << listen_addr << std::endl;
  server->Wait();
  return 0;
}
