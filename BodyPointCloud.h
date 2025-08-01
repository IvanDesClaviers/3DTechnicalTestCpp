#include <vector>
#include <list>
#include <optional>
#include <concepts>

const int IDEAL_WINDOW_SIZE = 5;
const int MIN_WINDOW_SIZE = 3;

using namespace std;

template<typename T>
concept has_xyz_data_member = requires(T v) { 
    { v.x } -> convertible_to<double>;
    { v.y } -> convertible_to<double>; 
    { v.z } -> convertible_to<double>;
};


//-----------------------------------------------------------------------------
//
class Point3D 
{
public:
    double x;
    double y;
    double z;

    Point3D() : x(0.0), y(0.0), z(0.0) {}
    Point3D(double x, double y, double z) : 
    x(x), 
    y(y), 
    z(z) 
    {}

    Point3D operator+(const Point3D& other) const {
        return Point3D(x + other.x, y + other.y, z + other.z);
    }

    Point3D operator-(const Point3D& other) const {
        return Point3D(x - other.x, y - other.y, z - other.z);
    }

    bool operator==(const Point3D& other) const {
        return x == other.x && y == other.y && z == other.z;
    }
};

//-----------------------------------------------------------------------------
//
struct BodyPoint {
    Point3D original;
    optional<Point3D> corrected; // If it is equal to original, it has not been corrected
};

//-----------------------------------------------------------------------------
//
template<typename Point>
requires has_xyz_data_member<Point>
class BodyPointCloud
{
public:
    BodyPointCloud() {
        pointCloud = {};
    }

    BodyPointCloud( vector<Point> pointCloud);

    void AddNewPoint( Point newPoint );
    void PrintCorrectedBodyPoints();
    double GetVelocityMagnitude( Point velocity);

protected:
    vector<BodyPoint> pointCloud;

    // Erroneous Body Point Definition: A body point is considered erroneous of 
    // the magnitude of the velocity vector between points Pi and Pi+1 is greater than
    // 3 times the average magnitude of the velocity vectors from the previous M points 
    // (inclusive, from Pi-1 to Pi-M-1), where M is the size of the sample window (see below).
    //  To be clear, velocity vectors should only be computed with consecutive pairs of points, 
    // so for M points in the sample window, you should compute M-1 velocity vectors 
    // (Pi-1 - Pi-2, Pi-2 - Pi-3, …, Pi-M+1 - Pi-M). Your calculation should be based exclusively 
    // on uncorrected points.
    double GetAverageVelocityVectorMagnitude( int index );

    Point3D GetVelocity( int index );
};
