# Testing Checklist

## Engine tests
- default configuration runs successfully
- JSON output is valid
- target password is validated correctly
- heuristic attempts are less than or equal to alphabetical attempts for demo case

## API tests
- health endpoint returns success
- simulate endpoint returns JSON
- invalid length returns a 400 error
- invalid target returns a 400 error

## Frontend checks
- form loads with demo values
- Run Simulation sends request successfully
- error messages are shown clearly
- top-K table is rendered correctly
- analysis text appears after run

## Manual demo check
- app opens in browser
- simulation completes without crash
- results are readable from projector distance
- theory section matches implementation claims
