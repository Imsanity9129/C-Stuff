#include "typelib.h"
#include <stdio.h>
#include <string.h>

/*
This is the implementation of the functions in typelib.h. 
Please read the comments in typelib.h before you start working on this file.
*/

letter_grade_t percentage_to_letter(float percentage) {
    // Return invalid if the percentage is outside the valid range.
    if (percentage < 0.0f || percentage > 100.0f) return GRADE_INVALID;

    // Check grade thresholds from highest to lowest, and return the corresponding letter grade.
    if (percentage >= 97.0f) return GRADE_A_PLUS;
    if (percentage >= 93.0f) return GRADE_A;
    if (percentage >= 90.0f) return GRADE_A_MINUS;
    if (percentage >= 87.0f) return GRADE_B_PLUS;
    if (percentage >= 83.0f) return GRADE_B;
    if (percentage >= 80.0f) return GRADE_B_MINUS;
    if (percentage >= 77.0f) return GRADE_C_PLUS;
    if (percentage >= 73.0f) return GRADE_C;
    if (percentage >= 70.0f) return GRADE_C_MINUS;
    if (percentage >= 67.0f) return GRADE_D_PLUS;
    if (percentage >= 63.0f) return GRADE_D;
    if (percentage >= 60.0f) return GRADE_D_MINUS;

    // Return F if the percentage is below 60.
    return GRADE_F;
}

float letter_to_percentage(letter_grade_t letter) {
    // Store the middle percentage value for each valid letter grade.
    static const float middle_percentages[] = {
        98.5f, 95.0f, 91.5f, 88.5f, 85.0f, 81.5f, 78.5f,
        75.0f, 71.5f, 68.5f, 65.0f, 61.5f, 30.0f
    };

    // If the letter grade is invalid, return -1
    if (letter == GRADE_INVALID) {
        return -1.0f;
    }

    // If the letter value is outside the valid index range, return -1
    if (letter < 0 || letter >= 13) {
        return -1.0f;
    }

    // Return the corresponding middle percentage for the letter grade.
    return middle_percentages[letter];
}

float letter_to_gpa(letter_grade_t letter) {

    // Return the GPA value that corresponds to the given letter grade.
    switch (letter) {

        case GRADE_A_PLUS:
        case GRADE_A:
            return 4.0f;

        case GRADE_A_MINUS:
            return 3.7f;

        case GRADE_B_PLUS:
            return 3.3f;

        case GRADE_B:
            return 3.0f;

        case GRADE_B_MINUS:
            return 2.7f;

        case GRADE_C_PLUS:
            return 2.3f;

        case GRADE_C:
            return 2.0f;

        case GRADE_C_MINUS:
            return 1.7f;

        case GRADE_D_PLUS:
            return 1.3f;

        case GRADE_D:
            return 1.0f;

        case GRADE_D_MINUS:
            return 0.7f;

        case GRADE_F:
            return 0.0f;

        // Return -1.0 if the letter grade is invalid.
        default:
            return -1.0f;
    }
}
student_t create_student(int student_id, const char first_name[], const char last_name[], int year_level, bool is_suspended) {

    // Create a student struct and initialize all fields to zero.
    student_t student = {0};

    // Set the student ID.
    student.student_id = student_id;

    // Set the year level.
    student.year_level = year_level;

    // Set the suspension status.
    student.is_suspended = is_suspended;

    // Copy the first name into the struct safely.
    strncpy(student.first_name, first_name, MAX_FIRST_NAME_LENGTH - 1);

    // Copy the last name into the struct safely.
    strncpy(student.last_name, last_name, MAX_LAST_NAME_LENGTH - 1);

    // Return the completed student struct.
    return student;
}

course_t create_course(const char course_code[], const char course_name[], int credits, int max_students) {

    // Create a course struct and initialize all fields to zero
    course_t course = {0};

    // Set the number of credits for the course
    course.credits = credits;

    // Set the maximum number of students allowed.
    course.max_students = max_students;

    // Copy the course code into the struct
    strncpy(course.course_code, course_code, MAX_COURSE_CODE_LENGTH - 1);

    // Copy the course name into the struct 
    strncpy(course.course_name, course_name, MAX_COURSE_NAME_LENGTH - 1);

    // Return the completed course struct.
    return course;
}

bool is_course_at_capacity(course_t course) {

    // Check if current enrollment is equal to the maximum allowed
    if (course.current_enrollment >= course.max_students) {
        return true;
    }

    // Otherwise the course is not full
    return false;
}

course_t add_student_to_course(course_t course, student_t student) {

    // If the course is full, return it unchanged
    if (course.current_enrollment >= course.max_students) {
        return course;
    }

    // Check if this student is already in the course
    for (int i = 0; i < course.current_enrollment; i = i + 1) {
        if (course.students[i].student_id == student.student_id) {
            return course;
        }
    }

    // Add the student at the next open spot
    course.students[course.current_enrollment] = student;

    // Increase the enrollment count
    course.current_enrollment = course.current_enrollment + 1;

    // Return the updated course
    return course;
}

int find_top_student(grade_t grades[], int num_grades, student_t students[], int num_students) {

    // Return -1 if inputs are invalid
    if (grades == NULL || students == NULL) {
        return -1;
    }
    if (num_grades <= 0 || num_students <= 0) {
        return -1;
    }

    int best_id = -1;
    float best_avg = -1.0f;

    // Go through each student and compute their average
    for (int i = 0; i < num_students; i++) {

        // Skip suspended students
        if (students[i].is_suspended) {
            continue;
        }

        // Compute this student's average using the helper function
        float avg = calculate_student_average(grades, num_grades, students[i].student_id);

        // Skip students who have no valid grades
        if (avg < 0.0f) {
            continue;
        }

        // Update the best student if this average is higher
        if (avg > best_avg) {
            best_avg = avg;
            best_id = students[i].student_id;
        }
    }

    // Return the student ID with the highest average
    return best_id;
}

int find_top_student(grade_t grades[], int num_grades, student_t students[], int num_students) {

    // Return -1 if any input is invalid
    if (grades == NULL || students == NULL || num_grades <= 0 || num_students <= 0) {
        return -1;
    }

    // Store the middle percentage value for each letter grade
    static const float middle_percentages[] = {
        98.5f, 95.0f, 91.5f, 88.5f, 85.0f, 81.5f, 78.5f,
        75.0f, 71.5f, 68.5f, 65.0f, 61.5f, 30.0f
    };

    // Create arrays to track each student's total and count
    float sums[num_students];
    int counts[num_students];

    // Initialize sums and counts to zero
    for (int i = 0; i < num_students; i++) {
        sums[i] = 0.0f;
        counts[i] = 0;
    }

    // Go through each grade
    for (int i = 0; i < num_grades; i++) {

        int student_index = -1;

        // Find the matching non-suspended student
        for (int j = 0; j < num_students; j++) {
            if (students[j].is_suspended) {
                continue;
            }

            if (students[j].student_id == grades[i].student_id) {
                student_index = j;
                break;
            }
        }

        // Skip if no valid student was found
        if (student_index == -1) {
            continue;
        }

        float percentage;

        // If the grade is already a percentage, use it
        if (grades[i].is_percentage) {
            percentage = grades[i].grade.percentage;

            // Skip invalid percentage values
            if (percentage < 0.0f || percentage > 100.0f) {
                continue;
            }
        } else {

            // Convert letter grade to percentage
            letter_grade_t letter = grades[i].grade.letter;

            // Skip invalid letter grades
            if (letter < GRADE_A_PLUS || letter > GRADE_F) {
                continue;
            }

            percentage = middle_percentages[letter];
        }

        // Add to that student's total
        sums[student_index] += percentage;

        // Increase that student's grade count
        counts[student_index]++;
    }

    // Track the top student and highest average
    int top_student_id = -1;
    float top_average = -1.0f;

    // Find the student with the highest average
    for (int i = 0; i < num_students; i++) {

        // Skip suspended students or students with no grades
        if (students[i].is_suspended || counts[i] == 0) {
            continue;
        }

        float average = sums[i] / (float)counts[i];

        // Update top student if this average is higher
        if (average > top_average) {
            top_average = average;
            top_student_id = students[i].student_id;
        }
    }

    // Return the student ID with the highest average
    return top_student_id;
}

float calculate_class_average(grade_t grades[], int num_grades,
                              student_t students[], int num_students) {

    // Return -1.0 if inputs are invalid
    if (grades == NULL || students == NULL) {
        return -1.0f;
    }

    if (num_grades <= 0 || num_students <= 0) {
        return -1.0f;
    }

    // Middle percentage values for each letter grade
    static const float grade_map[] = {
        98.5f, 95.0f, 91.5f, 88.5f, 85.0f, 81.5f, 78.5f,
        75.0f, 71.5f, 68.5f, 65.0f, 61.5f, 30.0f
    };

    float total_class_average = 0.0f;
    int counted_students = 0;

    // Iterate through each student
    for (int i = 0; i < num_students; i++) {

        // Skip suspended students
        if (students[i].is_suspended) {
            continue;
        }

        float student_total = 0.0f;
        int student_grade_count = 0;

        // Look through all grades for this student
        for (int j = 0; j < num_grades; j++) {

            if (grades[j].student_id != students[i].student_id) {
                continue;
            }

            float value;

            // If percentage grade, use it directly
            if (grades[j].is_percentage) {
                value = grades[j].grade.percentage;

                if (value < 0.0f || value > 100.0f) {
                    continue;
                }

            } else {

                letter_grade_t lg = grades[j].grade.letter;

                if (lg < GRADE_A_PLUS || lg > GRADE_F) {
                    continue;
                }

                value = grade_map[lg];
            }

            student_total += value;
            student_grade_count++;
        }

        // If this student had valid grades, include their average
        if (student_grade_count > 0) {
            total_class_average += (student_total / (float)student_grade_count);
            counted_students++;
        }
    }

    // If no valid students had grades, return -1.0
    if (counted_students == 0) {
        return -1.0f;
    }

    // Return final class average
    return total_class_average / (float)counted_students;
}

int count_students_by_year(student_t students[], int num_students, int year_level) {

    // Keep track of how many students match the conditions
    int count = 0;

    // Loop through all students
    for (int i = 0; i < num_students; i++) {

        // Check if the student is in the given year and not suspended
        if (students[i].year_level == year_level && !students[i].is_suspended) {
            count++;
        }
    }

    // Return the total number of matching students
    return count;
}

int calculate_total_credit_hours(course_t course) {

    // Get the current number of enrolled students
    int enrolled = course.current_enrollment;

    // If no students are enrolled, return 0
    if (enrolled <= 0) {
        return 0;
    }

    // Make sure we do not go past the maximum allowed students
    if (enrolled > MAX_STUDENTS) {
        enrolled = MAX_STUDENTS;
    }

    // Count how many enrolled students are not suspended
    int active_students = 0;

    for (int i = 0; i < enrolled; i++) {

        // Increase count if the student is not suspended
        if (!course.students[i].is_suspended) {
            active_students++;
        }
    }

    // Return total credit hours for active students
    return course.credits * active_students;
}

int find_most_popular_course(course_t courses[], int num_courses) {

    // Return -1 if the array is invalid or empty
    if (courses == NULL || num_courses <= 0) {
        return -1;
    }

    int max_enrollment = 0;
    int max_index = -1;

    // Loop through all courses
    for (int i = 0; i < num_courses; i++) {

        // Update if this course has more students than the current maximum
        if (courses[i].current_enrollment > max_enrollment) {
            max_enrollment = courses[i].current_enrollment;
            max_index = i;
        }
    }

    // If all courses have 0 enrollment, return -1
    if (max_enrollment == 0) {
        return -1;
    }

    // Return the index of the course with highest enrollment
    return max_index;
}

int find_student_in_course(course_t course, int student_id) {

    // Get the current number of enrolled students
    int enrolled = course.current_enrollment;

    // If no students are enrolled, return -1
    if (enrolled <= 0) {
        return -1;
    }

    // Make sure we do not go past the maximum allowed students
    if (enrolled > MAX_STUDENTS) {
        enrolled = MAX_STUDENTS;
    }

    // Loop through enrolled students
    for (int i = 0; i < enrolled; i++) {

        // Check if this student's ID matches
        if (course.students[i].student_id == student_id) {
            return i;
        }
    }

    // Return -1 if the student was not found
    return -1;
}
