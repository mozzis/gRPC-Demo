#include <grpcpp/grpcpp.h>

#include <cstdint>
#include <iostream>
#include <memory>
#include <string>

#include "sum.grpc.pb.h"

int main(int argc, char** argv) {
  const std::string server_addr = (argc > 1) ? argv[1] : "127.0.0.1:50051";
  const std::string client_name = (argc > 2) ? argv[2] : "sum-client";

  auto channel = grpc::CreateChannel(server_addr, grpc::InsecureChannelCredentials());
  auto stub = sumdemo::SumService::NewStub(channel);

  grpc::ClientContext subscribe_context;
  sumdemo::SubscriptionRequest request;
  request.set_client_name(client_name);

  std::unique_ptr<grpc::ClientReader<sumdemo::SumProblem>> reader(
      stub->SubscribeProblems(&subscribe_context, request));

  sumdemo::SumProblem problem;
  while (reader->Read(&problem)) {
    const int64_t result = problem.lhs() + problem.rhs();

    std::cout << "Received SumProblem id=" << problem.id() << " lhs=" << problem.lhs()
              << " rhs=" << problem.rhs() << " -> result=" << result << std::endl;

    grpc::ClientContext answer_context;
    sumdemo::SumAnswer answer;
    answer.set_problem_id(problem.id());
    answer.set_result(result);

    sumdemo::Ack ack;
    grpc::Status status = stub->SubmitAnswer(&answer_context, answer, &ack);
    if (!status.ok()) {
      std::cerr << "SubmitAnswer RPC failed: " << status.error_message() << std::endl;
      continue;
    }

    std::cout << "Server response: ok=" << std::boolalpha << ack.ok()
              << " message='" << ack.message() << "'" << std::endl;
  }

  grpc::Status subscribe_status = reader->Finish();
  if (!subscribe_status.ok()) {
    std::cerr << "SubscribeProblems RPC failed: " << subscribe_status.error_message() << std::endl;
    return 1;
  }

  std::cout << "Server closed stream. Client exiting." << std::endl;
  return 0;
}
