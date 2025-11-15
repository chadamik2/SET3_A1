#include <bits/stdc++.h>
using namespace std;

struct Circle {
    double x, y, r;
};

struct Rect {
    double xmin, xmax, ymin, ymax;
};

bool inside_intersection(double x, double y, const vector<Circle> &c) {
    for (const auto &cir: c) {
        double dx = x - cir.x;
        double dy = y - cir.y;
        if (dx * dx + dy * dy > cir.r * cir.r) {
            return false;
        }
    }
    return true;
}

double estimate_area_rect(const Rect &rect, const vector<Circle> &c, int N, mt19937_64 &rng) {
    uniform_real_distribution<double> dist_x(rect.xmin, rect.xmax);
    uniform_real_distribution<double> dist_y(rect.ymin, rect.ymax);

    int M = 0;
    for (int i = 0; i < N; ++i) {
        double x = dist_x(rng);
        double y = dist_y(rng);
        if (inside_intersection(x, y, c)) {
            ++M;
        }
    }

    double Srec = (rect.xmax - rect.xmin) * (rect.ymax - rect.ymin);
    return static_cast<double>(M) / static_cast<double>(N) * Srec;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<Circle> c(3);
    c[0] = {1.0, 1.0, 1.0};
    c[1] = {1.5, 2.0, sqrt(5.0) / 2.0};
    c[2] = {2.0, 1.5, sqrt(5.0) / 2.0};

    double S_true = 0.25 * M_PI + 1.25 * asin(0.8) - 1.0;

    Rect first{0.0, 3.2, 0.0, 3.2};
    Rect second{2 - sqrt(5.0) / 2.0, 2.0, 2 - sqrt(5.0) / 2.0, 2.0};

    int minN = 100;
    int maxN = 100000;
    int step = 500;
    int reps = 20;

    mt19937_64 rng(1);

    ofstream out("results.csv");
    out << "rect,n,estimate,rel_error\n";

    auto process_rect = [&](const string &name, const Rect &rect) {
        for (int N = minN; N <= maxN; N += step) {
            vector<double> ests;
            ests.reserve(reps);

            for (int k = 0; k < reps; ++k) {
                double S_hat = estimate_area_rect(rect, c, N, rng);
                ests.push_back(S_hat);
            }

            double sum = 0.0;
            for (double v: ests) sum += v;
            double mean_est = sum / ests.size();

            double rel_err = fabs(mean_est - S_true) / S_true;

            out << name << ","
                    << N << ","
                    << fixed << setprecision(10) << mean_est << ","
                    << rel_err << "\n";
        }
    };

    process_rect("first", first);
    process_rect("second", second);

    return 0;
}
