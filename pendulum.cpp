#include <pybind11/pybind11.h>
#include <cmath>

namespace py = pybind11;

class Pendulum
{
public:
    double theta; // angle in rad
    double omega; // angular velocity
    double length;
    double mass;
    double damping;
    double g;

    Pendulum(double theta, double length, double mass, double damping = 0.1, double g = 9.8)
        : theta(theta), omega(0), length(length), mass(mass), damping(damping), g(g) {}

    void derivatives(double theta, double omega, double &dtheta, double &domega)
    {
        dtheta = omega;
        domega = -(g / length) * sin(theta) - (damping / (mass * length * length)) * omega;
    }

    void step(double dt)
    {
        double k1_theta, k1_omega;
        double k2_theta, k2_omega;
        double k3_theta, k3_omega;
        double k4_theta, k4_omega;

        derivatives(theta, omega, k1_theta, k1_omega);
        derivatives(theta + 0.5 * dt * k1_theta, omega + 0.5 * dt * k1_omega, k2_theta, k2_omega);
        derivatives(theta + 0.5 * dt * k2_theta, omega + 0.5 * dt * k2_omega, k3_theta, k3_omega);
        derivatives(theta + dt * k3_theta, omega + dt * k3_omega, k4_theta, k4_omega);

        theta += (dt / 6.0) * (k1_theta + 2 * k2_theta + 2 * k3_theta + k4_theta);
        omega += (dt / 6.0) * (k1_omega + 2 * k2_omega + 2 * k3_omega + k4_omega);
    }

    double get_theta() const { return theta; }
};

PYBIND11_MODULE(pendulum, m)
{
    py::class_<Pendulum>(m, "Pendulum")
        .def(py::init<double, double, double, double, double>(),
             py::arg("theta"), py::arg("length"), py::arg("mass"),
             py::arg("damping") = 0.1, py::arg("g") = 9.8)
        .def("step", &Pendulum::step)
        .def("get_theta", &Pendulum::get_theta);
}
