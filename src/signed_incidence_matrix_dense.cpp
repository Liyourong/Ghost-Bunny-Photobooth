#include "signed_incidence_matrix_dense.h"

void signed_incidence_matrix_dense(
  const int n,
  const Eigen::MatrixXi & E,
  Eigen::MatrixXd & A)
{
  //////////////////////////////////////////////////////////////////////////////
  // Replace with your code
  A = Eigen::MatrixXd::Zero(E.rows(),n);
  
  for (int this_edge = 0; this_edge < E.rows(); this_edge++){
    int i = E(this_edge, 0);
    int j = E(this_edge, 1);

    A(this_edge, i) = 1.0;
    A(this_edge, j) = -1.0;
  }
  //////////////////////////////////////////////////////////////////////////////
}
