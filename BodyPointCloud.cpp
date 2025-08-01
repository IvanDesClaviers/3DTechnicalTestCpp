#include <iostream>
#include "BodyPointCloud.h"

using namespace std;

//-----------------------------------------------------------------------------
//
BodyPointCloud::BodyPointCloud( vector<Point> inputCloud ){
	this->pointCloud = {};

	for (Point3D p : inputCloud){
		AddNewPoint( p );
	}
}

//-----------------------------------------------------------------------------
//
void
BodyPointCloud::AddNewPoint( Point newPoint ){
	BodyPoint bodyPoint;

	bodyPoint.original = newPoint;
	bodyPoint.corrected = std::nullopt;
	
	this->pointCloud.push_back( bodyPoint );

	// Check if the (i-1)th point is Eroneous
	int indexToCorrect = this->pointCloud.size() - 1;
	
	if ( indexToCorrect >= 2 ){
		double eroneousScore = GetAverageVelocityVectorMagnitude( indexToCorrect );

		if (  eroneousScore  * 3 > GetVelocityMagnitude(  GetVelocity(indexToCorrect-2) ) && eroneousScore > 0 ){

			Point3D correctedPoint = Point3D(
				( this->pointCloud[indexToCorrect].original.x + this->pointCloud[indexToCorrect-2].original.x )/ 2.,
				( this->pointCloud[indexToCorrect].original.y + this->pointCloud[indexToCorrect-2].original.y )/ 2.,
				( this->pointCloud[indexToCorrect].original.z + this->pointCloud[indexToCorrect-2].original.z )/ 2.
			);
			this->pointCloud[indexToCorrect-1].corrected = correctedPoint;
		}
	}
}
//-----------------------------------------------------------------------------
//
Point
BodyPointCloud::GetVelocity( int index ){
	if (index == 0) {
		return Point3D();
	}
	if ( index < 0 || index > this->pointCloud.size() ) {
		std::cout << "Error"; 
		return Point3D();
	}
	return this->pointCloud[index].original -  this->pointCloud[index-1].original;
}

//-----------------------------------------------------------------------------
//
double
BodyPointCloud::GetAverageVelocityVectorMagnitude( int index ) {
	int windowSize = IDEAL_WINDOW_SIZE;
	while (windowSize > MIN_WINDOW_SIZE && index - windowSize < 0 ) {
		windowSize --;
	}

	// Return as it is
	if (windowSize == MIN_WINDOW_SIZE ){
		return -1.0;
	}

	// We use ORIGINAL POINTS to get the velocity
	double totalMagnitude = 0;
	for (int k = index - windowSize; k < index - 1; k++){
		totalMagnitude += GetVelocityMagnitude(  GetVelocity(k) );
	}

	// Window size is also equal to our time
	return totalMagnitude / windowSize;
}

//-----------------------------------------------------------------------------
//
double 
BodyPointCloud::GetVelocityMagnitude( Point velocity) {
	 return sqrt( velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z );
}

//-----------------------------------------------------------------------------
//
void
BodyPointCloud::PrintCorrectedBodyPoints(){
	std::cout << "[" ;
	for ( BodyPoint p : this->pointCloud){
		if ( p.corrected ) {
			std::cout << "[" <<  p.corrected->x << ", " <<  p.corrected->y << ", " << p.corrected->z << "]" << "- Corrected";
		} else{
			std::cout << "[" <<  p.original.x << ", " <<  p.original.y << ", " << p.original.z << "]";
		}
		std::cout << endl;
	}
	std::cout <<( "]" );
}

//-----------------------------------------------------------------------------
//
int 
main(int argc, char const *argv[])
{
	vector<Point3D> exampleBodyPoint = {};
	exampleBodyPoint.push_back(Point3D(10.0, 20.0, 30.0));
	exampleBodyPoint.push_back(Point3D(60.0, 70.1, 90.2));
	exampleBodyPoint.push_back(Point3D(9.8, 19.9, 29.8));
	exampleBodyPoint.push_back(Point3D(100.0, 200.0, 300.0));
	exampleBodyPoint.push_back(Point3D(10.1, 20.0, 30.1));
	exampleBodyPoint.push_back(Point3D(9.9, 19.8, 29.9));

	BodyPointCloud elbowBodyPoint = BodyPointCloud(exampleBodyPoint);

	elbowBodyPoint.PrintCorrectedBodyPoints();

	return 0;
}
