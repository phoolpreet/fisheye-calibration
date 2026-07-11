#include <cmath>
#include <opencv2/opencv.hpp>
#include <vector>

struct CircleEstimate
{
    cv::Point2f center;
    float radius;
};

inline static bool computeRadiusScore(const cv::Mat &gray, int cx, int cy, int &radius,
                                      double &score)
{

    // Maximum possible radius
    const int maxRadius = static_cast<int>(std::sqrt(cx * cx + cy * cy)) + 1;

    std::vector<double> sum(maxRadius + 1, 0.0);
    std::vector<int> count(maxRadius + 1, 0);

    // Radial accumulation
    for (int y = 0; y < gray.rows; ++y)
    {
        const uchar *row = gray.ptr<uchar>(y);

        for (int x = 0; x < gray.cols; ++x)
        {
            int dx = x - cx;
            int dy = y - cy;
            int r = static_cast<int>(std::sqrt(dx * dx + dy * dy));
            if (r <= maxRadius && row[x] > 15)
            {
                sum[r] += row[x];
                count[r]++;
            }
        }
    }

    // Mean intensity profile
    std::vector<double> profile(maxRadius + 1, 0.0);
    for (int r = 0; r <= maxRadius; ++r)
    {
        if (count[r] > 0)
            profile[r] = sum[r] / count[r];
    }

    // Smooth profile (moving average)
    const int window = 7;
    std::vector<double> smooth(profile.size());
    for (int r = 0; r <= maxRadius; ++r)
    {
        double s = 0;
        int c = 0;
        for (int k = -window; k <= window; ++k)
        {
            int rr = r + k;
            if (rr >= 0 && rr <= maxRadius)
            {
                s += profile[rr];
                c++;
            }
        }
        smooth[r] = s / c;
    }

    // Find strongest negative gradient
    double minGradient = 0.0;
    int bestRadius = 0;

    for (int r = 1; r < maxRadius; ++r)
    {
        double grad = smooth[r] - smooth[r - 1];
        if (grad < minGradient)
        {
            minGradient = grad;
            bestRadius = r;
        }
    }
    score = -minGradient;
    radius = bestRadius;
    return true;
}

inline CircleEstimate estimateFisheyeCircle(const cv::Mat &image, int searchRadius = 20)
{
    cv::Mat gray;
    if (image.channels() == 3)
        cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
    else
        gray = image;
    cv::Point initialCenter(image.cols / 2, image.rows / 2);

    CircleEstimate best;
    double bestScore = -1.0;
    for (int dy = -searchRadius; dy <= searchRadius; ++dy)
    {
        for (int dx = -searchRadius; dx <= searchRadius; ++dx)
        {
            int cx = initialCenter.x + dx;
            int cy = initialCenter.y + dy;
            int radius;
            double score;
            if (!computeRadiusScore(gray, cx, cy, radius, score))
            {
                continue;
            }
            if (score > bestScore)
            {
                bestScore = score;
                best.center = cv::Point2f(cx, cy);
                best.radius = radius;
            }
        }
    }
    return best;
}