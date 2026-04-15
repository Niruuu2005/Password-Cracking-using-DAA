# API Contract

## Endpoint
`POST /api/simulate`

## Request body
```json
{
  "targetPassword": "b1a2",
  "length": 4,
  "charset": "abc12",
  "topK": 10,
  "mustHaveLetter": true,
  "mustHaveDigit": true,
  "firstMustBeLetter": true,
  "noAdjacentEqual": true,
  "weights": "a:9,1:8,b:7,2:6,c:4"
}
```

## Response body
```json
{
  "ok": true,
  "targetPassword": "b1a2",
  "searchSpaceUpperBound": 625,
  "validCandidateCount": 108,
  "attemptsAlphabetical": 35,
  "attemptsHeuristic": 11,
  "targetInTopK": true,
  "feasibleWithinTopK": true,
  "complexityNote": "Worst-case search is exponential...",
  "classificationNote": "This simulator is best described as a constrained combinatorial search problem...",
  "topCandidates": [
    {"rank": 1, "password": "a1b2", "score": 30}
  ],
  "allCandidates": [
    {"rank": 1, "password": "a1b2", "score": 30}
  ]
}
```

## Health endpoint
`GET /api/health`

Example response:
```json
{
  "ok": true,
  "engineBuilt": true
}
```

## Validation rules
- `length` must be positive
- `topK` must be positive
- `charset` must not be empty
- `targetPassword` must use only allowed characters
- `targetPassword` must satisfy the selected rules
