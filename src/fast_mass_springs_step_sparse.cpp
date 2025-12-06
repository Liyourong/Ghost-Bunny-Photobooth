#include "fast_mass_springs_step_sparse.h"
#include <igl/matlab_format.h>

void fast_mass_springs_step_sparse(
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & E,
  const double k,
  const Eigen::VectorXi & b,
  const double delta_t,
  const Eigen::MatrixXd & fext,
  const Eigen::VectorXd & r,
  const Eigen::SparseMatrix<double>  & M,
  const Eigen::SparseMatrix<double>  & A,
  const Eigen::SparseMatrix<double>  & C,
  const Eigen::SimplicialLLT<Eigen::SparseMatrix<double> > & prefactorization,
  const Eigen::MatrixXd & Uprev,
  const Eigen::MatrixXd & Ucur,
  Eigen::MatrixXd & Unext)
{
  //////////////////////////////////////////////////////////////////////////////
  // Replace with your code
  Unext = Ucur;
  //local global algo from Time integration as energy optimization of https://github.com/ohnooj/computer-graphics-mass-spring-systems?tab=readme-ov-file: Pinned Vertices
  Eigen::MatrixXd d(E.rows(), 3);
  for(int iter = 0;iter < 50;iter++)
  {
    // d compute
    for (int this_edge = 0; this_edge < E.rows(); this_edge++){
      int i = E(this_edge, 0);
      int j = E(this_edge, 1);

      Eigen::RowVector3d diff = Unext.row(i) - Unext.row(j);
      d.row(this_edge) = (r(this_edge) / diff.norm()) * diff;
    }
    
    //global b = kAtd + y + penalty
    Eigen::MatrixXd y = M/ (delta_t * delta_t) * (2.0 * Ucur - Uprev) + fext;
    Eigen::MatrixXd penalty = 1e10 * (C.transpose() * (C * V));
    Eigen::MatrixXd b = k * (A.transpose() * d) + y + penalty;

    Unext = prefactorization.solve(b);

  }
  //////////////////////////////////////////////////////////////////////////////
}
