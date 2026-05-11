#include "osqp_test.h"

namespace Planning
{
	OsqpTest::OsqpTest() : Node("osqp_test_node") // osqp test
	{
		RCLCPP_INFO(this->get_logger(), "osqp_test_node created");
		test_problem();
	}

	void OsqpTest::test_problem()
	{
		Eigen::SparseMatrix<double> P(2, 2);       // P, matrix of 2nd order
		Eigen::VectorXd             Q(2);          // Q, vector of 1st order
		Eigen::SparseMatrix<double> A(2, 2);       // Unitary matrix
		Eigen::VectorXd             lowerBound(2); // lower boundary
		Eigen::VectorXd             upperBound(2); // Upper boundary

		P.insert(0, 0) = 2.0;
		P.insert(1, 1) = 2.0;
		std::cout << "P: " << std::endl
							<< P     << std::endl;
		
		Q << -2, -2;

		std::cout << "Q: " << std::endl
							<< Q     << std::endl;

		A.insert(0, 0) = 1.0;
		A.insert(1, 1) = 1.0;
		std::cout << "A: " << std::endl
							<< A     << std::endl;

		lowerBound << 0.0, 0.0;
		upperBound << 1.5, 1.5;

		// Create solver
		OsqpEigen::Solver solver;

		// Setting
		solver.settings()->setVerbosity(false); // Improving solving speed
		solver.settings()->setWarmStart(true);

		// Initialization
		solver.data()->setNumberOfVariables(2);
		solver.data()->setNumberOfConstraints(2);
		if (!solver.data()->setHessianMatrix(P))
		{
			RCLCPP_ERROR(this->get_logger(), "Failed to set Hessian matrix");
			return ;
		}

		if (!solver.data()->setGradient(Q))
		{
			RCLCPP_ERROR(this->get_logger(), "Failed to set gradient matrix");
			return ;
		}

		if (!solver.data()->setLinearConstraintsMatrix(A))
		{
			RCLCPP_ERROR(this->get_logger(), "Failed to set linear constraint matrix");
			return ;
		}

		if (!solver.data()->setLowerBound(lowerBound))
		{
			RCLCPP_ERROR(this->get_logger(), "Failed to set lower boundary matrix");
			return ;
		}

		if (!solver.data()->setUpperBound(upperBound))
		{
			RCLCPP_ERROR(this->get_logger(), "Failed to set upper boundary matrix");
			return ;
		}

		// 
		if (!solver.initSolver())
		{
			RCLCPP_ERROR(this->get_logger(), "Failed to initialize solver");
			return; 
		}

		Eigen::VectorXd QPSolution;

		// Get solution
		if (solver.solveProblem() != OsqpEigen::ErrorExitFlag::NoError)
		{
			RCLCPP_ERROR(this->get_logger(), "Failed to solve problem");
			return ;
		}

		QPSolution = solver.getSolution();
		std::cout << "QPSsolution: " << std::endl
							<< QPSolution      << std::endl;
	}
} // namespace Planning

int main(int argc, char * argv[])
{
	rclcpp::init(argc, argv);
	auto node = std::make_shared<Planning::OsqpTest>();
	rclcpp::spin(node);
	rclcpp::shutdown();
	return 0;
}