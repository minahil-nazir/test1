
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// ---------- Exception Handling ----------
class SimulationError : public std::runtime_error {
public:
    explicit SimulationError(const std::string& msg)
        : std::runtime_error(msg) {}
};

// ---------- Dose Class: Encapsulation ----------
class Dose {
    const double amountMg_;

public:
    explicit Dose(double mg) : amountMg_(mg) {
        if (mg <= 0)
            throw SimulationError("Dose must be positive");
    }

    double mg() const {
        return amountMg_;
    }
};

// ---------- Pharmacokinetic Parameters ----------
struct PKParameters {
    double ka;
    double vPerKg;
    double clPerKg;
};

// ---------- Drug Base Class ----------
class Drug {
    std::string name_;

protected:
    PKParameters p_;

public:
    Drug(std::string name, PKParameters p)
        : name_(std::move(name)), p_(p) {}

    virtual ~Drug() = default;

    const std::string& name() const {
        return name_;
    }

    const PKParameters& parameters() const {
        return p_;
    }

    virtual std::string classify(double peakMgPerL) const = 0;
};

// ---------- Theophylline Class: Inheritance ----------
class Theophylline : public Drug {
public:
    static constexpr double LABEL_V = 0.45;
    static constexpr double LABEL_CL = 0.65 * 60.0 / 1000.0;

    static constexpr double TARGET_LOW = 10.0;
    static constexpr double TOXIC = 20.0;

    explicit Theophylline(PKParameters p)
        : Drug("Theophylline", p) {}

    std::string classify(double peak) const override {
        if (peak < TARGET_LOW)
            return "below target";

        if (peak <= TOXIC)
            return "in target range";

        return "above safe limit";
    }
};

// ---------- Observation Structure ----------
struct Observation {
    double timeH;
    double conc;
};

// ---------- Patient Class ----------
class Patient {
    int id_;
    double weightKg_;
    std::vector<Observation> obs_;

public:
    Patient(int id, double weightKg)
        : id_(id), weightKg_(weightKg) {

        if (weightKg <= 0)
            throw SimulationError("Weight must be positive");
    }

    void addObservation(double t, double c) {
        obs_.push_back({t, c});
    }

    int id() const {
        return id_;
    }

    double weight() const {
        return weightKg_;
    }

    const std::vector<Observation>& observations() const {
        return obs_;
    }
};

// ---------- Abstract PKModel Class ----------
class PKModel {
public:
    virtual ~PKModel() = default;

    virtual std::string name() const = 0;

    virtual double concentration(
        const Dose&,
        const Patient&,
        const PKParameters&,
        double t
    ) const = 0;
};

// ---------- Analytical Model ----------
class AnalyticModel : public PKModel {
public:
    std::string name() const override {
        return "Analytic";
    }

    double concentration(
        const Dose& d,
        const Patient& pt,
        const PKParameters& p,
        double t
    ) const override {

        if (t <= 0)
            return 0.0;

        if (p.vPerKg <= 0 || p.ka <= 0 || p.clPerKg <= 0)
            throw SimulationError("Invalid model parameters");

        const double V = p.vPerKg * pt.weight();
        const double ke = p.clPerKg / p.vPerKg;

        // Special case when ka and ke are equal
        if (std::fabs(p.ka - ke) < 1e-9) {
            return (d.mg() / V) * ke * t * std::exp(-ke * t);
        }

        // Exact concentration formula
        return d.mg() * p.ka /
               (V * (p.ka - ke)) *
               (std::exp(-ke * t) - std::exp(-p.ka * t));
    }
};

// ---------- Runge-Kutta 4 Model ----------
class RungeKuttaModel : public PKModel {
    double maxStep_;

    struct State {
        double gut;
        double blood;
    };

public:
    explicit RungeKuttaModel(double maxStep = 0.05)
        : maxStep_(maxStep) {

        if (maxStep <= 0)
            throw SimulationError("Step must be positive");
    }

    std::string name() const override {
        return "Runge-Kutta 4";
    }

    double concentration(
        const Dose& d,
        const Patient& pt,
        const PKParameters& p,
        double t
    ) const override {

        if (t <= 0)
            return 0.0;

        if (p.vPerKg <= 0 || p.ka <= 0 || p.clPerKg <= 0)
            throw SimulationError("Invalid model parameters");

        const double ke = p.clPerKg / p.vPerKg;

        // Differential equations
        auto f = [&](State s) {
            return State{
                -p.ka * s.gut,
                p.ka * s.gut - ke * s.blood
            };
        };

        // Calculate an intermediate state
        auto step = [](State s, State k, double h) {
            return State{
                s.gut + h * k.gut,
                s.blood + h * k.blood
            };
        };

        const int n = static_cast<int>(
            std::ceil(t / maxStep_)
        );

        const double h = t / n;

        // Initial state: all drug is in the gut
        State s{d.mg(), 0.0};

        // Runge-Kutta calculations
        for (int i = 0; i < n; ++i) {

            State k1 = f(s);

            State k2 = f(step(s, k1, h / 2));

            State k3 = f(step(s, k2, h / 2));

            State k4 = f(step(s, k3, h));

            s.gut += h / 6.0 *
                (k1.gut + 2 * k2.gut + 2 * k3.gut + k4.gut);

            s.blood += h / 6.0 *
                (k1.blood + 2 * k2.blood +
                 2 * k3.blood + k4.blood);
        }

        return s.blood / (p.vPerKg * pt.weight());
    }
};

// ---------- ErrorStats: Operator Overloading ----------
class ErrorStats {
    double sq_ = 0;
    double abs_ = 0;
    int n_ = 0;

public:
    void add(double predicted, double observed) {
        const double e = predicted - observed;

        sq_ += e * e;
        abs_ += std::fabs(e);
        ++n_;
    }

    ErrorStats& operator+=(const ErrorStats& o) {
        sq_ += o.sq_;
        abs_ += o.abs_;
        n_ += o.n_;

        return *this;
    }

    double sumSquares() const {
        return sq_;
    }

    double rmse() const {
        return n_ ? std::sqrt(sq_ / n_) : 0;
    }

    double mae() const {
        return n_ ? abs_ / n_ : 0;
    }

    // Friend function
    friend std::ostream& operator<<(
        std::ostream& os,
        const ErrorStats& e
    ) {
        return os << "RMSE " << e.rmse()
                  << "  MAE " << e.mae()
                  << "  (n=" << e.n_ << ")";
    }
};

// ---------- Dataset: File Handling ----------
class Dataset {
    std::vector<Patient> patients_;

public:
    Dataset(const std::string& path, const Dose& studied) {

        std::ifstream in(path);

        if (!in)
            throw SimulationError("Cannot open " + path);

        std::string line;

        // Skip CSV header
        std::getline(in, line);

        std::map<int, Patient> byId;

        while (std::getline(in, line)) {

            line.erase(
                std::remove(line.begin(), line.end(), '"'),
                line.end()
            );

            std::stringstream ss(line);
            std::vector<std::string> c;

            std::string cell;

            while (std::getline(ss, cell, ',')) {
                c.push_back(cell);
            }

            if (c.size() < 6)
                continue;

            try {
                const int id = std::stoi(c[1]);

                const double wt = std::stod(c[2]);

                const double totalMg =
                    wt * std::stod(c[3]);

                // Keep doses within 1% of 320 mg
                if (std::fabs(totalMg - studied.mg()) >
                    0.01 * studied.mg()) {
                    continue;
                }

                auto result = byId.emplace(id, Patient(id, wt));

                result.first->second.addObservation(
                    std::stod(c[4]),
                    std::stod(c[5])
                );

            }
            catch (const std::exception&) {
                throw SimulationError("Invalid CSV data");
            }
        }

        for (auto& kv : byId) {
            patients_.push_back(kv.second);
        }

        if (patients_.size() < 2) {
            throw SimulationError(
                "Not enough patients in " + path
            );
        }
    }

    const std::vector<Patient>& patients() const {
        return patients_;
    }
};

// ---------- Summary Structure ----------
struct Summary {
    double cmax;
    double tmax;
    double auc;
};

// ---------- Simulator: Composition and Polymorphism ----------
class Simulator {
    Dose dose_;
    std::unique_ptr<PKModel> model_;

public:
    Simulator(
        Dose dose,
        std::unique_ptr<PKModel> model
    )
        : dose_(dose), model_(std::move(model)) {

        if (!model_) {
            throw SimulationError("Simulator needs a model");
        }
    }

    const PKModel& model() const {
        return *model_;
    }

    // Calculate concentration at a particular time
    double at(
        const Patient& pt,
        const PKParameters& p,
        double t
    ) const {

        return model_->concentration(dose_, pt, p, t);
    }

    // Compare predicted and observed values
    ErrorStats evaluate(
        const Patient& pt,
        const PKParameters& p
    ) const {

        ErrorStats e;

        for (const auto& o : pt.observations()) {
            e.add(at(pt, p, o.timeH), o.conc);
        }

        return e;
    }

    // Calculate peak, peak time and AUC
    Summary summarise(
        const Patient& pt,
        const PKParameters& p
    ) const {

        Summary s{0, 0, 0};

        double prev = 0;

        const int steps = 2400;

        for (int i = 1; i <= steps; ++i) {

            const double t = i * 0.01;

            const double c = at(pt, p, t);

            // Trapezoidal rule for AUC
            s.auc += (prev + c) / 2.0 * 0.01;

            if (c > s.cmax) {
                s.cmax = c;
                s.tmax = t;
            }

            prev = c;
        }

        return s;
    }
};

// ---------- Calibrator: Parameter Fitting ----------
class Calibrator {
    const Simulator& sim_;

    double cost(
        const std::vector<const Patient*>& pts,
        const PKParameters& p
    ) const {

        ErrorStats e;

        for (const auto* pt : pts) {
            e += sim_.evaluate(*pt, p);
        }

        return e.sumSquares();
    }

public:
    explicit Calibrator(const Simulator& sim)
        : sim_(sim) {}

    PKParameters fit(
        const std::vector<const Patient*>& pts,
        PKParameters p,
        bool onlyKa
    ) const {

        std::vector<double PKParameters::*> free{
            &PKParameters::ka
        };

        if (!onlyKa) {
            free.push_back(&PKParameters::vPerKg);
            free.push_back(&PKParameters::clPerKg);
        }

        double best = cost(pts, p);

        for (double step = 0.2; step > 1e-6;) {

            bool improved = false;

            for (auto m : free) {

                for (double factor :
                    {1 + step, 1 / (1 + step)}) {

                    PKParameters q = p;

                    q.*m *= factor;

                    const double c = cost(pts, q);

                    if (c < best) {
                        best = c;
                        p = q;
                        improved = true;
                    }
                }
            }

            if (!improved) {
                step /= 2;
            }
        }

        return p;
    }
};

// ---------- MAIN FUNCTION ----------
int main(int argc, char** argv) {

    try {

        // CSV file name
        const std::string path =
            argc > 1 ? argv[1] : "Theoph.csv";

        // Fixed dose
        const Dose dose(320.0);

        // Load dataset
        const Dataset data(path, dose);

        // Create two different models
        const Simulator sim(
            dose,
            std::make_unique<AnalyticModel>()
        );

        const Simulator rk(
            dose,
            std::make_unique<RungeKuttaModel>()
        );

        const Calibrator cal(sim);

        // Initial parameters
        const PKParameters start{
            1.5,
            Theophylline::LABEL_V,
            Theophylline::LABEL_CL
        };

        std::cout << std::fixed << std::setprecision(3);

        std::cout << "Dose: " << dose.mg()
                  << " mg, patients: "
                  << data.patients().size() << "\n";

        // Store patient addresses
        std::vector<const Patient*> all;

        for (const auto& pt : data.patients()) {
            all.push_back(&pt);
        }

        // Fit all patients
        const Theophylline drug(
            cal.fit(all, start, false)
        );

        const PKParameters& p = drug.parameters();

        std::cout << "\nFitted parameters:\n";

        std::cout << "ka: " << p.ka << " 1/h\n";

        std::cout << "V: " << p.vPerKg << " L/kg\n";

        std::cout << "CL: " << p.clPerKg << " L/h/kg\n";

        std::cout << "Half-life: "
                  << std::log(2.0) * p.vPerKg / p.clPerKg
                  << " h\n";

        // ---------- EXPERIMENT 1 ----------
        std::cout << "\nExperiment 1: Leave one patient out\n";

        std::cout << "ID    Label    Fitted\n";

        ErrorStats label, fitted;

        for (const auto* test : all) {

            std::vector<const Patient*> train;

            for (const auto* q : all) {
                if (q != test) {
                    train.push_back(q);
                }
            }

            const ErrorStats a =
                sim.evaluate(
                    *test,
                    cal.fit(train, start, true)
                );

            const ErrorStats b =
                sim.evaluate(
                    *test,
                    cal.fit(train, start, false)
                );

            std::cout << std::setw(2) << test->id()
                      << "    " << a.rmse()
                      << "    " << b.rmse() << "\n";

            label += a;
            fitted += b;
        }

        std::cout << "\nLabel: " << label << "\n";
        std::cout << "Fitted: " << fitted << "\n";

        // ---------- EXPERIMENT 2 ----------
        std::cout << "\nExperiment 2: "
                  << rk.model().name()
                  << " vs "
                  << sim.model().name() << "\n";

        double worst = 0;

        for (const auto* pt : all) {

            for (const auto& o : pt->observations()) {

                worst = std::max(
                    worst,
                    std::fabs(
                        rk.at(*pt, p, o.timeH) -
                        sim.at(*pt, p, o.timeH)
                    )
                );
            }
        }

        std::cout << "Largest difference: "
                  << std::scientific << worst
                  << std::fixed << " mg/L\n";

        // ---------- EXPERIMENT 3 ----------
        std::cout << "\nExperiment 3: Different weights\n";

        std::cout << "Weight   Cmax   Tmax   AUC0-24   Class\n";

        for (double w : {50.0, 60.0, 70.0, 80.0, 90.0}) {

            const Summary s =
                sim.summarise(Patient(0, w), p);

            std::cout << std::setprecision(0) << w
                      << std::setprecision(2)
                      << "      " << s.cmax
                      << "   " << s.tmax
                      << "   " << s.auc
                      << "   " << drug.classify(s.cmax)
                      << "\n";
        }

        // ---------- SAVE RESULTS TO CSV ----------
        std::ofstream out("curve_70kg.csv");

        if (!out) {
            throw SimulationError(
                "Cannot create curve_70kg.csv"
            );
        }

        out << "time_h,conc_mg_per_L\n";

        const Patient typical(0, 70.0);

        for (int i = 0; i <= 96; ++i) {

            const double t = i * 0.25;

            out << t << ","
                << sim.at(typical, p, t)
                << "\n";
        }

        out.close();

        std::cout << "\nWrote curve_70kg.csv\n";

        return 0;
    }

    catch (const std::exception& e) {

        std::cerr << "\nError: " << e.what() << "\n";

        return 1;
    }
}





