#include <grpcpp/grpcpp.h>

#include <iostream>
#include <memory>
#include <string>

#include "sum.grpc.pb.h"

class SumServiceImpl final : public sumdemo::SumService::Service {
 public:
  grpc::Status GetSum(grpc::ServerContext* /*context*/, const sumdemo::SumProblem* problem,
                        sumdemo::SumAnswer* answer) override {
    const int64_t result = problem->lhs() + problem->rhs();
    answer->set_result(result);

    std::cout << "Processed SumProblem lhs=" << problem->lhs() << " rhs=" << problem->rhs()
              << " -> result=" << result << std::endl;

    return grpc::Status::OK;
  }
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
