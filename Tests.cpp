#include "Staque.h"
// For the 11th requirement of the assignment I made a separate tests file

// Stop the tests if a check fails
void checkTest(bool condition) {
    if (!condition)
        throw runtime_error("Test failed");
}

// Insert alll the values from the given array
void insertTestValues(Staque &s, const int values[], int size) {
    for (int i = 0; i < size; i++) {
        s.insert(values[i]);
        // Check the links after each insertion
        checkTest(s.validateIntegrity());
    }
}

// Compare the current state of the Staque with the expected results
void checkState(const Staque &s, const int expected[], int size) {
    checkTest(s.validateIntegrity());
    checkTest(s.getSize() == size);

    // Display both results for comparison
    cout << "Expected: (front) ";
    for (int i = 0; i < size; i++)
        cout << expected[i] << " ";
    cout << "(back)" << endl;
    cout << "Actual:  " << s << endl;

    // Use a copy to check the order without changing the original Staque
    Staque copy(s);
    checkTest(copy.validateIntegrity());

    // remove works from the back, so read the array backward
    for (int i = size - 1; i >= 0; i--) {
        checkTest(copy.remove() == expected[i]);
        checkTest(copy.validateIntegrity());
    }

    // The copy should be empty after removing all the expected values
    checkTest(copy.empty());
    cout << "Valid" << endl;
}

void runTests() {
    cout << "Test 1: Main 12-number sequence" << endl;
    {
        Staque s;
        // Main sequence with negatives, zero and duplicates
        int values[12] = {2, -4, -4, 4, 0, -2, 9, -7, 6, 8, 8, -2};
        cout << "Input: ";
        for (int i = 0; i < 12; i++)
            cout << values[i] << " ";
        cout << endl;

        // Check the empty Staque before inserting anything
        checkState(s, nullptr, 0);
        insertTestValues(s, values, 12);

        // Expected order after inserting all 12 values
        int expected1[] = {-2, 8, 8, 6, -2, 0, 4, -4, -4, 2, 9, -7};
        checkState(s, expected1, 12);

        // Both -4 and 8 appear twice
        checkTest(s.count(-4) == 2 && s.count(8) == 2);
        checkTest(s.contains(-4));   // Checks for an existing value
        checkTest(!s.contains(100)); // Checks for a nonexistent value

        // Remove two even values and one odd value
        checkTest(s.remove(2, 1) == 3);
        int expected2[] = {8, 6, -2, 0, 4, -4, -4, 2, 9};
        checkState(s, expected2, 9);

        // Only the first occurrence of -4 should be removved
        checkTest(s.removeValue(-4));
        int expected3[] = {8, 6, -2, 0, 4, -4, 2, 9};
        checkState(s, expected3, 8);
    }

    cout << "Test 2: Only even values" << endl;
    {
        Staque s;
        int values[] = {2, 4, -6};
        insertTestValues(s, values, 3);

        // Even values are inserted in reverse order at the front
        int expected1[] = {-6, 4, 2};
        checkState(s, expected1, 3);

        // The most recently inserted even value should be removed
        checkTest(s.remove(true) == -6);
        int expected2[] = {4, 2};
        checkState(s, expected2, 2);
    }

    cout << "Test 3: Only odd values" << endl;
    {
        Staque s;
        int values[] = {1, -3, 5};
        insertTestValues(s, values, 3);

        // Odd values keep their insertion order
        int expected1[] = {1, -3, 5};
        checkState(s, expected1, 3);

        checkTest(s.remove(false) == 5);
        int expected2[] = {1, -3};
        checkState(s, expected2, 2);

        // Test the default removal from the back as well
        checkTest(s.remove() == -3);
        int expected3[] = {1};
        checkState(s, expected3, 1);
    }

    cout << "Test 4: Failed batch removal (alternating input)" << endl;
    {
        Staque s;
        // Alternating values with both even and odd duplicates
        int values[] = {2, 3, 2, 3};
        insertTestValues(s, values, 4);
        int expected1[] = {2, 2, 3, 3};
        checkState(s, expected1, 4);
        bool failed = false;
        try {
            // There are only two odd values so this should fail
            s.remove(1, 3);
        } catch (const out_of_range &e) {
            failed = true;
            cout << e.what() << endl;
        }

        // Make sure the exception was thrown
        checkTest(failed);

        // Check against the same expected state as before the removal
        checkState(s, expected1, 4);
    }

    cout << "Test 5: Copy constructor and assignment" << endl;
    {
        Staque s;
        int values[] = {2, 3, 4};
        insertTestValues(s, values, 3);
        int expected1[] = {4, 2, 3};
        checkState(s, expected1, 3);

        // Test the copy constructor
        Staque copy(s);
        checkState(copy, expected1, 3);

        // Give the second Staque an existing value before assignment
        Staque assigned;
        assigned.insert(9);
        checkTest(assigned.validateIntegrity());

        // The old value should be replaced by the copied values
        assigned = s;
        checkState(assigned, expected1, 3);

        // All three Staques should have the same values and order
        checkTest(copy == s && assigned == s);

        // Change the original and check that both copies stay the same
        s.remove(true);
        int expected2[] = {2, 3};
        checkState(s, expected2, 2);
        checkState(copy, expected1, 3);
        checkState(assigned, expected1, 3);
    }

    cout << "Test 6: Reverse, clear and empty Staque" << endl;
    {
        Staque s;
        int values[] = {2, 3, 4, 5};
        insertTestValues(s, values, 4);
        int expected1[] = {4, 2, 3, 5};
        checkState(s, expected1, 4);

        // Check if all the values are now in the opposite order
        s.reverse();
        int expected2[] = {5, 3, 2, 4};
        checkState(s, expected2, 4);

        // Make sure clear leaves an empty and valid Staque
        s.clear();
        checkState(s, nullptr, 0);

        // Removing from an empty staque should cause an error
        bool failed = false;
        try {
            s.remove();
        } catch (const out_of_range &e) {
            failed = true;
            cout << e.what() << endl;
        }

        checkTest(failed);
        checkState(s, nullptr, 0);
    }

    // This is only reached if none of the checks failed
    cout << "All six tests passed." << endl;
}
