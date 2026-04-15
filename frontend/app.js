const simulationForm = document.getElementById('simulation-form');
const loginForm = document.getElementById('login-form');
const loadDemoButton = document.getElementById('load-demo');
const stopReplayButton = document.getElementById('stop-replay');
const loginPasswordInput = document.getElementById('loginPassword');
const loginSubmitButton = document.getElementById('login-submit');
const statusMessage = document.getElementById('status-message');
const replayModeLabel = document.getElementById('replay-mode-label');
const attemptCounter = document.getElementById('attempt-counter');
const lastResult = document.getElementById('last-result');
const crackStatus = document.getElementById('crack-status');
const signalIndicator = document.getElementById('signal-indicator');
const attemptLogBody = document.getElementById('attempt-log-body');
const queueNote = document.getElementById('queue-note');

let latestResult = null;
let latestPayloadSignature = '';
let activeReplayId = 0;
let isReplaying = false;
let pendingReplayAttempt = null;
let loggedAttempts = 0;
const INPUT_FILL_DELAY_MS = 20;
const ATTEMPT_RESOLVE_DELAY_MS = 15;
const POST_ATTEMPT_DELAY_MS = 20;

function delay(ms) {
    return new Promise((resolve) => window.setTimeout(resolve, ms));
}

function getPayload() {
    return {
        targetPassword: document.getElementById('targetPassword').value.trim(),
        length: Number(document.getElementById('length').value),
        topK: Number(document.getElementById('topK').value),
        charset: document.getElementById('charset').value.trim(),
        weights: document.getElementById('weights').value.trim(),
        mustHaveLetter: document.getElementById('mustHaveLetter').checked,
        mustHaveDigit: document.getElementById('mustHaveDigit').checked,
        firstMustBeLetter: document.getElementById('firstMustBeLetter').checked,
        noAdjacentEqual: document.getElementById('noAdjacentEqual').checked,
    };
}

function getPayloadSignature(payload) {
    return JSON.stringify(payload);
}

function getReplayMode() {
    return document.getElementById('replayMode').value;
}

function formatModeLabel(mode) {
    return mode === 'alphabetical' ? 'Alphabetical traversal' : 'Heuristic traversal';
}

function setStatus(message) {
    statusMessage.textContent = message;
}

function setSignal(text, tone) {
    signalIndicator.textContent = text;
    signalIndicator.dataset.tone = tone;
}

function setLastResult(text, tone = 'idle') {
    lastResult.textContent = text;
    lastResult.dataset.tone = tone;
}

function setCrackStatus(text, tone = 'idle') {
    crackStatus.textContent = text;
    crackStatus.dataset.tone = tone;
}

function resetAttemptLog() {
    loggedAttempts = 0;
    attemptLogBody.innerHTML = `
        <tr class="empty-row">
            <td colspan="4">No submissions yet.</td>
        </tr>
    `;
}

function appendAttemptLog({ attempt, password, mode, success }) {
    if (attemptLogBody.querySelector('.empty-row')) {
        attemptLogBody.innerHTML = '';
    }

    const row = document.createElement('tr');
    row.className = success ? 'success-row' : 'fail-row';
    row.innerHTML = `
        <td>${attempt}</td>
        <td class="codeish">${password}</td>
        <td>${formatModeLabel(mode)}</td>
        <td>${success ? 'Cracked' : 'Rejected'}</td>
    `;
    attemptLogBody.appendChild(row);
}

function renderSummary(result) {
    document.getElementById('attemptsAlphabetical').textContent = result.attemptsAlphabetical;
    document.getElementById('attemptsHeuristic').textContent = result.attemptsHeuristic;
    document.getElementById('searchSpaceUpperBound').textContent = result.searchSpaceUpperBound;
    document.getElementById('targetInTopK').textContent = result.targetInTopK ? 'YES' : 'NO';
    document.getElementById('complexityNote').textContent = result.complexityNote;
    document.getElementById('classificationNote').textContent = result.classificationNote;

    queueNote.textContent =
        `Alphabetical queue: ${result.alphabeticalSequence.length} candidates. ` +
        `Heuristic queue: ${result.heuristicSequence.length} candidates. ` +
        `Target lands at attempt ${result.attemptsHeuristic} in heuristic mode and ` +
        `${result.attemptsAlphabetical} in alphabetical mode.`;
}

function getReplaySequence(result, mode) {
    return mode === 'alphabetical' ? result.alphabeticalSequence : result.heuristicSequence;
}

async function runAnalysis(forceRefresh = false) {
    const payload = getPayload();
    const signature = getPayloadSignature(payload);

    if (!forceRefresh && latestResult && latestPayloadSignature === signature) {
        return latestResult;
    }

    setStatus('Building candidate queue...');
    setSignal('QUEUE', 'busy');

    const response = await fetch('/api/simulate', {
        method: 'POST',
        headers: {
            'Content-Type': 'application/json',
        },
        body: JSON.stringify(payload),
    });

    const data = await response.json();

    if (!response.ok || !data.ok) {
        throw new Error(data.error || 'Queue generation failed');
    }

    latestResult = data;
    latestPayloadSignature = signature;
    renderSummary(data);
    return data;
}

function cancelPendingReplay() {
    if (pendingReplayAttempt?.resolve) {
        pendingReplayAttempt.resolve(null);
    }
    pendingReplayAttempt = null;
}

function stopReplay(announce = true) {
    activeReplayId += 1;
    isReplaying = false;
    cancelPendingReplay();

    if (announce) {
        setSignal('IDLE', 'idle');
        setStatus('Replay stopped.');
        setCrackStatus('Stopped', 'error');
    }
}

async function resolveAttempt(candidate, attempt, mode) {
    loginSubmitButton.disabled = true;
    await delay(ATTEMPT_RESOLVE_DELAY_MS);

    const success = Boolean(latestResult && candidate === latestResult.targetPassword);
    loggedAttempts = attempt;
    appendAttemptLog({ attempt, password: candidate, mode, success });
    setLastResult(success ? 'Cracked' : 'Rejected', success ? 'success' : 'error');

    loginSubmitButton.disabled = false;
    return { success };
}

async function submitReplayCandidate(candidate, attempt, mode, replayId) {
    return new Promise((resolve) => {
        pendingReplayAttempt = { candidate, attempt, mode, replayId, resolve };
        loginForm.requestSubmit();
    });
}

async function startReplay() {
    stopReplay(false);
    resetAttemptLog();
    loginPasswordInput.value = '';
    attemptCounter.textContent = '0 / 0';
    setLastResult('No submissions yet', 'idle');
    setCrackStatus('Running', 'busy');

    const result = await runAnalysis(true);
    const mode = getReplayMode();
    const sequence = getReplaySequence(result, mode);

    if (!sequence.length) {
        setSignal('EMPTY', 'error');
        setStatus('No valid candidates were generated.');
        setCrackStatus('Not cracked', 'error');
        return;
    }

    activeReplayId += 1;
    const replayId = activeReplayId;
    isReplaying = true;
    replayModeLabel.textContent = formatModeLabel(mode);
    setSignal('RUNNING', 'busy');
    setStatus(`Replaying ${sequence.length} generated passwords through the local login form.`);

    for (let index = 0; index < sequence.length; index += 1) {
        if (!isReplaying || replayId !== activeReplayId) {
            return;
        }

        const candidate = sequence[index];
        const attempt = index + 1;
        attemptCounter.textContent = `${attempt} / ${sequence.length}`;
        loginPasswordInput.value = candidate;
        await delay(INPUT_FILL_DELAY_MS);

        const outcome = await submitReplayCandidate(candidate, attempt, mode, replayId);

        if (!outcome || !isReplaying || replayId !== activeReplayId) {
            return;
        }

        if (outcome.success) {
            isReplaying = false;
            setSignal('MATCH', 'success');
            setStatus(`Cracked after ${attempt} submissions in ${formatModeLabel(mode).toLowerCase()}.`);
            setCrackStatus(`Cracked at ${attempt}`, 'success');
            return;
        }

        await delay(POST_ATTEMPT_DELAY_MS);
    }

    isReplaying = false;
    setSignal('EXHAUSTED', 'error');
    setStatus('Replay exhausted the generated queue without a match.');
    setCrackStatus('Not cracked', 'error');
}

simulationForm.addEventListener('submit', async (event) => {
    event.preventDefault();

    try {
        await startReplay();
    } catch (error) {
        stopReplay(false);
        setSignal('ERROR', 'error');
        setStatus(`Error: ${error.message}`);
    }
});

loginForm.addEventListener('submit', async (event) => {
    event.preventDefault();

    if (!latestResult) {
        setSignal('IDLE', 'idle');
        setStatus('Generate a queue first before submitting passwords.');
        return;
    }

    const queuedAttempt = pendingReplayAttempt;
    const candidate = loginPasswordInput.value;
    const mode = queuedAttempt?.mode || getReplayMode();
    const attempt = queuedAttempt?.attempt || (loggedAttempts + 1);

    pendingReplayAttempt = null;
    const outcome = await resolveAttempt(candidate, attempt, mode);

    if (queuedAttempt?.resolve) {
        queuedAttempt.resolve(outcome);
        return;
    }

    setSignal(outcome.success ? 'MATCH' : 'MANUAL', outcome.success ? 'success' : 'busy');
    setCrackStatus(outcome.success ? `Cracked at ${attempt}` : 'Not cracked', outcome.success ? 'success' : 'error');
    setStatus(
        outcome.success
            ? `Manual local submission cracked the target on attempt ${attempt}.`
            : `Manual local submission rejected candidate ${candidate}.`
    );
});

loadDemoButton.addEventListener('click', () => {
    document.getElementById('targetPassword').value = 'b1a2';
    document.getElementById('length').value = '4';
    document.getElementById('topK').value = '10';
    document.getElementById('charset').value = 'abc12';
    document.getElementById('weights').value = 'a:9,1:8,b:7,2:6,c:4';
    document.getElementById('mustHaveLetter').checked = true;
    document.getElementById('mustHaveDigit').checked = true;
    document.getElementById('firstMustBeLetter').checked = true;
    document.getElementById('noAdjacentEqual').checked = true;
    document.getElementById('replayMode').value = 'heuristic';
    setSignal('IDLE', 'idle');
    setStatus('Baseline profile loaded.');
    setCrackStatus('Not started', 'idle');
});

stopReplayButton.addEventListener('click', () => {
    stopReplay(true);
});

resetAttemptLog();
