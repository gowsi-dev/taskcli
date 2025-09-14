# taskcli 
Build a CLI app to track your tasks and manage your to-do list. 

# Set Up Your Development Environment
    * g++ 14.2.0
    * nolhmann library for access the json data and store the data in json file

# Requirements

    The application should run from the command line, accept user actions and inputs as arguments, and store the tasks in a JSON file. The user should be able to:

    * Add, Update, and Delete tasks

    * Mark a task as in progress or done

    * List all tasks

    * List all tasks that are done

    * List all tasks that are not done

    * List all tasks that are in progress

    * Use a JSON file to store the tasks in the current directory.

# Task Properties

    Each task should have the following properties:

    id: A unique identifier for the task

    description: A short description of the task

    status: The status of the task (todo, in-progress, done)

    createdAt: The date and time when the task was created

    updatedAt: The date and time when the task was last updated

# Sample Input Output
    Adding a new task
        task-cli add "Buy groceries"
    Output: Task added successfully (ID: 1)

# Full project description page url
    https://roadmap.sh/projects/task-tracker