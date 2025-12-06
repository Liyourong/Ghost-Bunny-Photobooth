#include "fast_mass_springs_precomputation_dense.h"
#include "signed_incidence_matrix_dense.h"
#include <Eigen/Dense>

bool fast_mass_springs_precomputation_dense(
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & E,
  const double k,
  const Eigen::VectorXd & m,
  const Eigen::VectorXi & b,
  const double delta_t,
  Eigen::VectorXd & r,
  Eigen::MatrixXd & M,
  Eigen::MatrixXd & A,
  Eigen::MatrixXd & C,
  Eigen::LLT<Eigen::MatrixXd> & prefactorization)
{
  /////////////////////////////////////////////////////////////////////////////
  // Replace with your code
  Eigen::MatrixXd Q = Eigen::MatrixXd::Identity(V.rows(),V.rows());
  
  // length sccaler
  r.resize(E.rows());
  for (int edge = 0; edge < E.rows(); edge++) {
    int i = E(edge, 0);
    int j = E(edge, 1);
    r(edge) = (V.row(i) - V.row(j)).norm();
  }

  // mass mij = mi or 0
  M = Eigen::MatrixXd::Zero(V.rows(), V.rows());
  for (int i = 0; i < V.rows(); i++) {
    M(i, i) = m(i);
  }

  signed_incidence_matrix_dense(V.rows(), E, A);

  // for penalty in https://github.com/ohnooj/computer-graphics-mass-spring-systems?tab=readme-ov-file: Pinned Vertices
  C = Eigen::MatrixXd::Zero(b.rows(), V.rows());
  for (int i = 0; i < b.rows(); i++) {
    C(i, b(i)) = 1.0;
  }

  //Q=kAtA+M/t^2+pealty
  //magic number from: reference: https://github.com/ohnooj/computer-graphics-mass-spring-systems?tab=readme-ov-file: Pinned Vertices
  Eigen::MatrixXd penalty = 1e10 * (C.transpose() * C);
  Q = k * (A.transpose() * A) + (M / (delta_t * delta_t)) + penalty;

  /////////////////////////////////////////////////////////////////////////////
  prefactorization.compute(Q);
  return prefactorization.info() != Eigen::NumericalIssue;
}
