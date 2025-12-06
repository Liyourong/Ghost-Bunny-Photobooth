#include "fast_mass_springs_step_dense.h"
#include <igl/matlab_format.h>

void fast_mass_springs_step_dense(
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & E,
  const double k,
  const Eigen::VectorXi & b,
  const double delta_t,
  const Eigen::MatrixXd & fext,
  const Eigen::VectorXd & r,
  const Eigen::MatrixXd & M,
  const Eigen::MatrixXd & A,
  const Eigen::MatrixXd & C,
  const Eigen::LLT<Eigen::MatrixXd> & prefactorization,
  const Eigen::MatrixXd & Uprev,
  const Eigen::MatrixXd & Ucur,
  Eigen::MatrixXd & Unext)
{
  //////////////////////////////////////////////////////////////////////////////
  // Replace with your code

  static Eigen::VectorXi is_head;
  static bool initialized = false;
  static double global_time = 0.0;

  if (!initialized) {
    is_head.setZero(V.rows());

    double y_min = V.col(1).minCoeff();
    double y_max = V.col(1).maxCoeff();
    double threshold = y_min + 0.5 * (y_max - y_min); // manually set 60% of the rabbit to breath, to miic the breathing motuion

    for (int i = 0; i < V.rows(); ++i) {
      if (V(i,1) > threshold) {
        is_head(i) = 1;
      }
    }
    initialized = true;
  }

  global_time += delta_t;


  Eigen::MatrixXd y = (1.0 / (delta_t * delta_t)) * M * (2.0 * Ucur - Uprev) + fext;


  double breath = 50.0; // breath
  double s = std::sin(2.0 * M_PI * 1 * global_time);

  Eigen::MatrixXd breath_disp = Eigen::MatrixXd::Zero(V.rows(), 3);
  for (int i = 0; i < V.rows(); ++i){
    if (is_head(i)) {
      breath_disp(i,1) += breath * s; // vertical breath force
    }
  }
  y += breath_disp;

  Unext = Ucur;
  Eigen::MatrixXd d(E.rows(), 3);

  for (int iter = 0; iter < 50; ++iter) {
    // Local step: compute per-spring targets d_e
    for (int this_edge = 0; this_edge < E.rows(); this_edge++)
    {
      int i = E(this_edge,0);
      int j = E(this_edge,1);

      Eigen::RowVector3d diff = Unext.row(i) - Unext.row(j);
      d.row(this_edge) = (r(this_edge) / diff.norm()) * diff;

    }

    Eigen::MatrixXd penalty = 1e10 * (C.transpose() * (C * V));
    Eigen::MatrixXd b = k * (A.transpose() * d) + y + penalty;

    Unext = prefactorization.solve(b);
  }
  //////////////////////////////////////////////////////////////////////////////
}
