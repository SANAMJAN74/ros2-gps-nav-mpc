#ifndef MPC_CONTROLLER__ROBOT_DYNAMICS_HPP_
#define MPC_CONTROLLER__ROBOT_DYNAMICS_HPP_

#include <Eigen/Dense>

namespace mpc_controller
{

/**
 * @brief Differential-drive robot dynamics model.
 *
 * State: [x, y, theta]
 * Input: [v, omega]  (linear velocity, angular velocity)
 *
 * dx/dt = v * cos(theta)
 * dy/dt = v * sin(theta)
 * dtheta/dt = omega
 */
class RobotDynamics
{
public:
  static constexpr int STATE_DIM = 3;   // x, y, theta
  static constexpr int INPUT_DIM = 2;   // v, omega

  using StateVec = Eigen::Vector<double, STATE_DIM>;
  using InputVec = Eigen::Vector<double, INPUT_DIM>;
  using StateMat = Eigen::Matrix<double, STATE_DIM, STATE_DIM>;
  using InputMat = Eigen::Matrix<double, STATE_DIM, INPUT_DIM>;

  RobotDynamics() = default;

  /**
   * @brief Continuous-time dynamics: dx/dt = f(x, u)
   */
  StateVec dynamics(const StateVec & state, const InputVec & input) const;

  /**
   * @brief Discrete-time state update using Euler integration.
   * x_{k+1} = x_k + dt * f(x_k, u_k)
   */
  StateVec step(const StateVec & state, const InputVec & input, double dt) const;

  /**
   * @brief Linearized A matrix: df/dx evaluated at (state, input)
   */
  StateMat jacobian_state(const StateVec & state, const InputVec & input) const;

  /**
   * @brief Linearized B matrix: df/du evaluated at (state, input)
   */
  InputMat jacobian_input(const StateVec & state, const InputVec & input) const;

  /**
   * @brief Normalize angle to [-pi, pi]
   */
  static double normalize_angle(double angle);
};

}  // namespace mpc_controller

#endif  // MPC_CONTROLLER__ROBOT_DYNAMICS_HPP_
