#include "mpc_controller/robot_dynamics.hpp"
#include <cmath>

namespace mpc_controller
{

RobotDynamics::StateVec RobotDynamics::dynamics(
  const StateVec & state, const InputVec & input) const
{
  const double theta = state(2);
  const double v = input(0);
  const double omega = input(1);

  StateVec dxdt;
  dxdt(0) = v * std::cos(theta);   // dx/dt
  dxdt(1) = v * std::sin(theta);   // dy/dt
  dxdt(2) = omega;                 // dtheta/dt

  return dxdt;
}

RobotDynamics::StateVec RobotDynamics::step(
  const StateVec & state, const InputVec & input, double dt) const
{
  StateVec next_state = state + dt * dynamics(state, input);
  next_state(2) = normalize_angle(next_state(2));
  return next_state;
}

RobotDynamics::StateMat RobotDynamics::jacobian_state(
  const StateVec & state, const InputVec & input) const
{
  const double theta = state(2);
  const double v = input(0);

  // A = df/dx
  // [ 0  0  -v*sin(theta) ]
  // [ 0  0   v*cos(theta) ]
  // [ 0  0   0            ]
  StateMat A = StateMat::Zero();
  A(0, 2) = -v * std::sin(theta);
  A(1, 2) = v * std::cos(theta);

  return A;
}

RobotDynamics::InputMat RobotDynamics::jacobian_input(
  const StateVec & state, const InputVec & /*input*/) const
{
  const double theta = state(2);

  // B = df/du
  // [ cos(theta)  0 ]
  // [ sin(theta)  0 ]
  // [ 0           1 ]
  InputMat B = InputMat::Zero();
  B(0, 0) = std::cos(theta);
  B(1, 0) = std::sin(theta);
  B(2, 1) = 1.0;

  return B;
}

double RobotDynamics::normalize_angle(double angle)
{
  while (angle > M_PI) {
    angle -= 2.0 * M_PI;
  }
  while (angle < -M_PI) {
    angle += 2.0 * M_PI;
  }
  return angle;
}

}  // namespace mpc_controller
