# User Flow

## After entering the application

### Step 1: User lands on the home screen
The user sees:
- project title
- short explanation
- simulation form

### Step 2: User enters configuration
The user provides:
- target password
- password length
- character set
- required constraints
- top-K value
- optional character weights

### Step 3: User clicks **Run Simulation**
The frontend sends the request to the backend.

### Step 4: Backend runs the C++ engine
The backend builds the engine if needed and executes it with the selected rules.

### Step 5: User sees result dashboard
The user sees:
- alphabetical attempts
- heuristic attempts
- search-space upper bound
- top-K likely passwords
- whether the target is in top-K
- complexity note
- classification note

### Step 6: User compares strategies
The user can explain:
- why heuristic order performs better
- how Branch and Bound prunes weak branches
- why worst-case complexity remains exponential

## Best presentation narrative
The user flow should support this demo story:
1. show input rules
2. run default example
3. compare attempts
4. show top-K results
5. explain pruning
6. conclude with complexity and NP discussion
