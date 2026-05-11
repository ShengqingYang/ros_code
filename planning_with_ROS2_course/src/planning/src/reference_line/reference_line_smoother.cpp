#include "reference_line_smoother.h"

namespace Planning
{
	ReferenceLineSmoother::ReferenceLineSmoother()
	{
		RCLCPP_INFO(rclcpp::get_logger("ReferenceLineSmoother"), "ReferenceLineSmoother initialized.");

		// Read configuration files
		reference_line_config_ = std::make_unique<ConfigReader>();
		reference_line_config_->read_reference_line_config();
	}
	void ReferenceLineSmoother::smooth_reference_line(Referline &refer_line) // Reference line smoother
	{
		const int n = refer_line.refer_line.size();
		if (n < 3)
		{
			return;
		}

		// Generate P-matrix
		Eigen::Matrix2d I  = Eigen::Matrix2d::Identity();
		Eigen::Matrix2d W1 = 2.0 * w1 * I;
		Eigen::Matrix2d W2 = 2.0 * w2 * I;
		Eigen::Matrix2d W3 = 2.0 * w3 * I;

		Eigen::Matrix2d block1 = W1 + W2 + W3;
		Eigen::Matrix2d block2 = -2.0 * W1 - W2;
		Eigen::Matrix2d block3 = -4.0 * W1 - W2;
		Eigen::Matrix2d block4 = 5.0 * W1 + 2.0 * W2 + W3;
		Eigen::Matrix2d block5 = 6.0 * W1 + 2.0 * W2 + W3;

		Eigen::MatrixXd P_tmp = Eigen::MatrixXd::Zero(2 * n, 2 * n);

		if (n == 3)
		{
			// Upper triangle part
			// |W1+W2+W3  -2W1-W2      W1      |
			// |           4W1+2W2+W3 -2W1-W2  |
			// |                       W1+W2+W3|

			// Only the upper triangle need to be filled
			P_tmp.block<2, 2>(0, 0) = block1;
			P_tmp.block<2, 2>(0, 2) = block2;
			P_tmp.block<2, 2>(0, 4) = W1;
			P_tmp.block<2, 2>(2, 2) = 4.0 * W1 + 2.0 * W2 + W3;
			P_tmp.block<2, 2>(2, 4) = block2;
			P_tmp.block<2, 2>(4, 4) = block1;
		}
		else
		{
			// Upper triangle part
			// |W1+W2+W3  -2W1-W2       W1           0            0     ...    0       |
			// |           5W1+2W2+W3  -4W1-W2       W1           0     ...    0       |
			// |                        6W1+2W2+W3  -4W1-W2       W1    ...    0       |
			// |                                     .            .            .       |
			// |                                     .            .            .       |
			// |                                     6W1+2W2+W3  -4W1-W2       W1      |
			// |                                                  5W1+2W2+W3  -2W1-W2  |
			// |                                                               W1+W2+W3|

			// Only the upper triangle need to be filled
			for (int i = 0; i < n; ++i)
			{
				if (i == 0)
				{
					P_tmp.block<2, 2>(i * 2, i * 2)       = block1;
					P_tmp.block<2, 2>(i * 2, (i + 1) * 2) = block2;
					P_tmp.block<2, 2>(i * 2, (i + 2) * 2) = W1;
				}
				else if (i == 1)
				{
					P_tmp.block<2, 2>(i * 2, i * 2)       = block4;
					P_tmp.block<2, 2>(i * 2, (i + 1) * 2) = block3;
					P_tmp.block<2, 2>(i * 2, (i + 2) * 2) = W1;
				}
				else if (i == n - 2)
				{
					P_tmp.block<2, 2>(i * 2, i * 2)       = block4;
					P_tmp.block<2, 2>(i * 2, (i + 1) * 2) = block2;
				}
				else if (i == n - 1)
				{
					P_tmp.block<2, 2>(i * 2, i * 2)       = block1;
				}
				else
				{
					P_tmp.block<2, 2>(i * 2, i * 2)       = block5;
					P_tmp.block<2, 2>(i * 2, (i + 1) * 2) = block3;
					P_tmp.block<2, 2>(i * 2, (i + 2) * 2) = W1;
				}
			}
		}

		// Build P and A matrice
		P_tmp = P_tmp.selfadjointView<Eigen::Upper>();      // Build symmetric matrix by upper triangle matrix
		Eigen::SparseMatrix<double> P = P_tmp.sparseView(); // Transfer to sparse matrix

		Eigen::MatrixXd A_tmp = Eigen::MatrixXd::Identity(2 * n, 2 * n);
		Eigen::SparseMatrix<double> A = A_tmp.sparseView();

		// Coordinate of original point
		Eigen::VectorXd X(2 * n);
		for (int i = 0; i < n; ++i)
		{
			X(i * 2)     = refer_line.refer_line[i].pose.pose.position.x;
			X(i * 2 + 1) = refer_line.refer_line[i].pose.pose.position.y;
		}

		Eigen::VectorXd Q = -2.0 * X;                                 // Matrix of 1st order
		Eigen::VectorXd buff = Eigen::VectorXd::Constant(2 * n, 0.2); // Abweichungsbereich, dynamische Spaltenvektor mit 2 * n Zeilen wo alle Werte 2.0 sind.

		buff(0) = buff(1) = buff(2 * n - 2) = buff(2 * n - 1) = 0.0;
		Eigen::VectorXd lowerBound = X - buff;
		Eigen::VectorXd upperBound = X + buff;

		// Create solver
		OsqpEigen::Solver solver;

		// Setting
		solver.settings()->setVerbosity(false); // Improving solving speed
		solver.settings()->setWarmStart(true);

		// Initialization
		solver.data()->setNumberOfVariables(2 * n);
		solver.data()->setNumberOfConstraints(2 * n);
		if (!solver.data()->setHessianMatrix(P))
		{
			return ;
		}

		if (!solver.data()->setGradient(Q))
		{
			return ;
		}

		if (!solver.data()->setLinearConstraintsMatrix(A))
		{
			return ;
		}

		if (!solver.data()->setLowerBound(lowerBound))
		{
			return ;
		}

		if (!solver.data()->setUpperBound(upperBound))
		{
			return ;
		}

		// 
		if (!solver.initSolver())
		{
			return; 
		}

		Eigen::VectorXd QPSolution;

		// Get solution
		if (solver.solveProblem() != OsqpEigen::ErrorExitFlag::NoError)
		{
			return ;
		}

		QPSolution = solver.getSolution();
		
		// Update the data from result vector into refer_line
		for (int i = 0; i < n; ++i)
		{
			refer_line.refer_line[i].pose.pose.position.x = QPSolution(i * 2);
			refer_line.refer_line[i].pose.pose.position.y = QPSolution(i * 2 + 1);
		}
	}
}