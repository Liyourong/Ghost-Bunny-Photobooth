#include "fast_mass_springs_precomputation_sparse.h"
#include "signed_incidence_matrix_sparse.h"
#include <vector>

bool fast_mass_springs_precomputation_sparse(
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & E,
  const double k,
  const Eigen::VectorXd & m,
  const Eigen::VectorXi & b,
  const double delta_t,
  Eigen::VectorXd & r,
  Eigen::SparseMatrix<double>  & M,
  Eigen::SparseMatrix<double>  & A,
  Eigen::SparseMatrix<double>  & C,
  Eigen::SimplicialLLT<Eigen::SparseMatrix<double> > & prefactorization)
{
  /////////////////////////////////////////////////////////////////////////////
  // Replace with your code
  Eigen::SparseMatrix<double> Q(V.rows(), V.rows());

  // length sccaler
  r.resize(E.rows());
  for (int edge = 0; edge < E.rows(); edge++) {
    int i = E(edge, 0);
    int j = E(edge, 1);
    r(edge) = (V.row(i) - V.row(j)).norm();
  }

  // mass mij = mi or 0
  std::vector<Eigen::Triplet<double>> triplets_mass;
  triplets_mass.reserve(V.rows());
  for (int i = 0; i < V.rows(); i++) {
    triplets_mass.emplace_back(i, i, m(i));
  }
  M.resize(V.rows(), V.rows());
  M.setFromTriplets(triplets_mass.begin(), triplets_mass.end());

  signed_incidence_matrix_sparse(V.rows(), E, A);
  
  // for penalty in https://github.com/ohnooj/computer-graphics-mass-spring-systems?tab=readme-ov-file: Pinned Vertices
  std::vector<Eigen::Triplet<double>> triplets_c;
  triplets_c.reserve(b.rows());
  for (int i = 0; i < b.rows(); i++) {
    triplets_c.emplace_back(i, b(i), 1.0);
  }
  C.resize(b.rows(), V.rows());
  C.setFromTriplets(triplets_c.begin(), triplets_c.end());

  //Q=kAtA+M/t^2+pealty
  //magic number from: reference: https://github.com/ohnooj/computer-graphics-mass-spring-systems?tab=readme-ov-file: Pinned Vertices
  Eigen::SparseMatrix<double> penalty = 1e10 * (C.transpose() * C);
  Q = k * (A.transpose() * A) + (M / (delta_t * delta_t)) + penalty;

  /////////////////////////////////////////////////////////////////////////////
  prefactorization.compute(Q);
  return prefactorization.info() != Eigen::NumericalIssue;
}
