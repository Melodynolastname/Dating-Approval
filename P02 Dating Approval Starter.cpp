//P02DatingApprovalStarter
#include <iostream>
#include <vector>
#include <unordered_map>
#include <memory>
#include <stdexcept>

using namespace std;

// ##################################################################################
//  struct:  Employee
//    Represents a single employee node in the org chart.
//    Owns its directReports via unique_ptr so that destroying an employee node
//        destroys its entire subtree.
// ##################################################################################
struct Employee {
	int id;											// employee ID
	Employee* supervisor;							// null for root
	vector<unique_ptr<Employee>> directReports;		// Employee owns its direct reports
	


	explicit Employee(int id) : id(id), supervisor(nullptr) {}
	// ===============================================================================
	//	addEmployee()
	//		Transfer ownership of an employee into the current employee's directReports list.
	//		Sets the employee's supervisor pointer back to this employee before storing it.
	//		Returns a raw pointer to the newly added employee for convenience,
	//			ownership stays here
	// ===============================================================================
	Employee* addEmployee(unique_ptr<Employee> employee) {
			/***  TO BE COMPLETED ***/
		employee->supervisor = this;
		this->directReports.push_back(employee);
		return this->directReports.back().get();
	}
};

// ##################################################################################
//	class:  OrgChart
//		Builds a rooted org chart tree and answers queries
//		using the depth-leveling algorithm:
//
//		1. Preprocess: one depth first search to record every employee's depth.   O(n)
//		2. Query:      walk the deeper node up until both are at equal depth,
//                     then walk both up together until they meet. O(d)
//
// ##################################################################################

class OrgChart {
public:

	// ===============================================================================
	// Constructor:  Construct the OrgChart (tree) with a single root node.
	// ===============================================================================
	explicit OrgChart(int root_id) {
		auto r = make_unique<Employee>(root_id);
		root = r.get();						// keep a raw ptr for quick root access
		root_owner = move(r);				// tree owns the root (and whole tree)
		index[root_id] = root;              // register root in lookup index
	}

	// ===============================================================================
	//	addDirectReport()
	//		Add a new node with the given id as a direct report of parent_id.
	//		Throws if the id already exists or parent_id is not found.
	//		Creates a new employee using make_unique
	//		Transfer ownership to supervisor using addEmployee and move
	//			addEmployee() returns raw ptr to employee just created
	//		Add employee to index
	//		Returns employee ptr
	// ===============================================================================
	Employee* addDirectReport(int empId, int superId) {
		/***  TO BE COMPLETED ***/
		//check if employee exist

		if (getEmployee(superId) == nullptr || getEmployee(empId) != nullptr) {
			throw;
			//checks if the SuperId doesn't exist or if the empId is already in there 
		}
		auto super = getEmployee(superId);
		auto emp = super->addEmployee(make_unique<Employee>(empId));
		index.insert(empId, emp->id);
		return emp;
	}

	// ===============================================================================
	//	removeEmployee()
	//		Remove an employee and its direct reports from the org chart
	//			effectively removes employee and entire subtree rooted at employee
	//		Throws error if the empId is not found or if attempting to remove the root.
	//
	//		After removal, startSetDepthMap() must be called again before any queries
	//						or printing org chart
	// ===============================================================================
	void removeEmployee(int empId) {
		/***  TO BE COMPLETED ***/
		auto curr = getEmployee(empId);
		if (curr->id != root_owner->id || curr == nullptr) {
			throw;
		}
		//cant kill the boss
		if (curr->directReports.size() != 0) {
			//recursively goes to the last employee
			for (int i = 0; i < curr->directReports.size(); i++) {
				removeEmployee(curr->directReports.at(i)->id);
			}
			//after reaching the final employee it begins to erase the current then climbs back up deleting all of the employees
		}
		removeFromIndex(curr);
		//if not i could just do

		removeFromDepth(curr);
		//maybe a little to progressive


	}


	// ===============================================================================
	// getEmployee() -- Employee lookup by id. Returns nullptr if not found.
	// ===============================================================================
	Employee* getEmployee(int id) {
		auto it = index.find(id);
		return it != index.end() ? it->second : nullptr;
	}

	// ===============================================================================
	// startSetDepthMap()
	//		Kick off a setDepthMap from the root to populate the depth map.
	//		Must be called once after all nodes have been added,
	//		before any findApprover() queries are made.
	// ===============================================================================
	void startSetDepthMap() {
		setDepthMap(root, 0);   // start at root with depth 0
		isMapReady = true;
	}

	// ===============================================================================
	// findApprover()
	//		Return the lowest common supervisor of employees uid and vid using depth-leveling
	// ===============================================================================
	Employee* findApprover(int uid, int vid) {
		/***  TO BE COMPLETED ***/
		//set depthmap creatorthing here
		if (isMapReady == false){ startSetDepthMap(); }
		auto Yuuri = getEmployee(uid);
		auto Chito = getEmployee(vid);
		int Yuuri_depth = depth.at(Yuuri->id);
		int Chito_depth = depth.at(Chito->id);
		Employee* Tsukumizu;
		//readable variables
		//check the depth

		//checks if vid's supervisor is uid
		//if they both have the same supervisor then thats the person
		//also if it goes all the way to the root then it will just return the root

		//not sure how to remove all these if statements
		//maybe a switch could work
		if (Yuuri->supervisor->id == Chito->supervisor->id) {
			return Yuuri->supervisor;
		}
		//this checks if either of their supervisors have the same id
		else if (Yuuri->supervisor->id == Chito->id) {
			return Chito;
		}
		//checks if uid's supervisor is vid
		else if (Chito->id == Yuuri->supervisor->id) {
			return Yuuri;
		}
		else if (Yuuri_depth > Chito_depth) {
			//if they don't then by the power of recursion
			//search until these gay girls can find someone to approve
			Tsukumizu = findApprover(Yuuri->id, Chito->supervisor->id);
		}
		else if (Yuuri_depth < Chito_depth) {
			Tsukumizu = findApprover(Yuuri->supervisor->id, Chito->id);
			//allows the uid to 
		}
		else {
			Tsukumizu = findApprover(Yuuri->supervisor->id, Chito->supervisor->id);
		}
		return Tsukumizu;
	}


	// ===============================================================================
	// printOrgChart() function
	//		Recursively print the org chart with appropriate indentation characters.
	//		Shows each employee's id and precomputed depth.
	// ===============================================================================
	void printOrgChart(const Employee* emp = nullptr,
		const string& prefix = "",
		bool is_last = true) {
		/***  TO BE COMPLETED ***/
	}

private:
	Employee* root = nullptr;				// raw ptr to root (no ownership)
	unique_ptr<Employee> root_owner;		// actual owner of entire tree
	unordered_map<int, Employee*> index;	// id / employee node, lookup
	unordered_map<int, int> depth;			// id / depth, filled by setDepthMap
	bool isMapReady = false;				// check to make sure depth map is set

	// ===============================================================================
	// setDepthMap() -- Recursive DFS — visits every node exactly once.
	//
	//		For each node:
	//			 1. Store its depth in the depth map.
	//			 2. Recurse into each child with depth + 1.
	// ===============================================================================
	void setDepthMap(Employee* emp, int d) {
		/***  TO BE COMPLETED ***/
		Employee* curr = emp;
		if (curr->directReports.size() != 0) {
			//BFS RIGHT NOW
			for (int i = 0; i < curr->directReports.size(); i++) {
				depth.insert(curr->directReports[i]->id, d);
				setDepthMap(curr->directReports[i].get(), d + 1);
			}
		}
		depth.insert(curr->id, d);
	}

	// ===============================================================================
	// removeFromIndex()
	//		Recursively remove a employee node and all its descendants
	//		from the index map and depth lookup map before the subtree is destroyed.
	// ===============================================================================
	void removeFromIndex(Employee* emp) {
		/***  TO BE COMPLETED ***/
		index.erase(emp->id);
	}
	//well they are both unordered maps why wouldn't it work????
	//added
	// ===============================================================================
	// removeFromDepth()
	//		Recursively remove a employee node and all its descendants
	//		from the depth map before the subtree is destroyed.
	// ===============================================================================
	void removeFromDepth(Employee* emp) {
		depth.erase(emp->id);
	}
};


// ##################################################################################
int main() {

	// Declare an OrgChart
	// Add direct reports to org chart which should in turn add employee
	// Set the depth map for each employee
	// Print the org chart
	// Do specified queries
	// Remove employee 5
	// Reset the depth map
	// Print the org chart
	// Remove employee 2
	// Reset the depth map
	// Print the org chart
}
