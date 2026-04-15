# Master Build Prompt

Use the following prompt with a coding model to build, test, refine, and presentation-polish the entire project in one go.

---

## Prompt

You are a senior full-stack engineer, algorithm instructor, technical writer, and software reviewer. Build a complete, clean, presentation-ready academic project named **PassBound Lab**.

### Project goal
Build an **educational web application** for the problem statement:

**Secure Password Cracking Simulation (Ethical Hacking)**

The project must simulate password cracking under constraints and compare search strategies. The app must be academic, ethical, and clearly explain the theory.

### Problem requirements to satisfy
1. Generate combinations using **Backtracking**
2. Optimize search using **Branch and Bound**
3. Analyze complexity as **Exponential vs Polynomial**
4. Include **NP-style / NP-complete discussion** carefully and honestly
5. Improve performance using **heuristics** and compare strategies

### Important framing
Do **not** frame the app as a real attack tool. Frame it as a **learning simulator** or **algorithm lab** for ethical hacking education.

### Technical constraints
- Keep the **main search algorithm in C++**
- The project must be a **web application**
- The web app should use the compiled **C++ executable** through a backend layer
- Keep both **C++ code and application code simple, well-commented, and easy to understand**
- Prioritize clarity over cleverness

### Recommended architecture
Use this architecture unless a simpler equivalent is better:
- **Frontend:** plain HTML, CSS, and vanilla JavaScript
- **Backend:** Python Flask
- **Core engine:** C++ executable invoked by the backend with subprocess

### Required features
#### Web application
- Home / main page with project title and short explanation
- Input form for:
  - target password
  - password length
  - charset
  - top-K
  - mustHaveLetter
  - mustHaveDigit
  - firstMustBeLetter
  - noAdjacentEqual
  - optional character weights
- Run Simulation button
- Results dashboard showing:
  - alphabetical backtracking attempts
  - heuristic backtracking attempts
  - search-space upper bound
  - total valid candidates
  - top-K likely passwords
  - whether target is inside top-K
  - complexity note
  - classification note

#### C++ engine
Implement:
- password validation under constraints
- alphabetical backtracking
- heuristic-guided backtracking
- Branch and Bound for top-K likely candidates
- ranking candidates by weight score
- JSON output for backend integration

Keep the code:
- beginner-friendly
- strongly commented
- modular
- not over-engineered

#### Theory coverage
Add proper documentation explaining:
- why backtracking is exponential in worst case
- why heuristics help only in practice
- why Branch and Bound reduces explored branches
- how to discuss the problem in NP terms without making false claims

### Deliverables
Generate the complete repository with this structure:

```text
passbound-lab/
├── backend/
├── cpp/
├── frontend/
├── docs/
├── tests/
├── scripts/
├── README.md
└── .gitignore
```

### Docs required in `docs/`
Create complete, polished markdown docs:
- `PROJECT_OVERVIEW.md`
- `PROBLEM_ALIGNMENT.md`
- `ARCHITECTURE.md`
- `USER_FLOW.md`
- `API_CONTRACT.md`
- `COMPLEXITY_AND_NP.md`
- `PRESENTATION_GUIDE.md`
- `TESTING_CHECKLIST.md`

### Code quality requirements
- Use meaningful variable names
- Add comments before major logic blocks
- Avoid advanced patterns unless necessary
- Prefer readability over compactness
- Make the frontend code very easy to follow
- Make the backend code very easy to follow
- Make the C++ engine especially simple and complete

### Testing requirements
- include at least one test for the C++ engine output
- include at least one backend API test
- ensure the project runs locally with a single simple command
- fix any obvious issues found during testing

### Presentation refinement requirements
Refine the UI and docs so the project is suitable for:
- college submission
- viva
- live demo
- presentation slides

### UX requirements
The app should feel like:
- an algorithm visualizer
- a cybersecurity teaching tool
- a clean educational demo

It should **not** feel like:
- a real attack panel
- a dark-hacker gimmick
- an over-styled dashboard

### Output format
Produce:
1. the full folder structure
2. all source files
3. all docs
4. setup instructions
5. test instructions
6. sample demo input
7. brief explanation of how each module maps to the problem statement

### Final quality bar
Before finishing, review the project as if you were both:
- a professor checking assignment coverage
- a beginner reading the code for the first time

If something is too clever, simplify it.
If something is incomplete, complete it.
If something is vague, document it.
If something looks bad in a presentation, polish it.

Now build the complete project.

---
