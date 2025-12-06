#include "signed_incidence_matrix_sparse.h"
#include <vector>

void signed_incidence_matrix_sparse(
  const int n,
  const Eigen::MatrixXi & E,
  Eigen::SparseMatrix<double>  & A)
{
  //////////////////////////////////////////////////////////////////////////////
  // Replace with your code
  std::vector<Eigen::Triplet<double> > ijv;
  ijv.reserve(2 * E.rows());

  for (int this_edge = 0; this_edge < E.rows(); this_edge++){
    int i = E(this_edge, 0);
    int j = E(this_edge, 1);

    ijv.emplace_back(this_edge, i, 1.0);
    ijv.emplace_back(this_edge, j, -1.0);
  }
  
  A.resize(E.rows(),n);
  A.setFromTriplets(ijv.begin(),ijv.end());
  //////////////////////////////////////////////////////////////////////////////
}
