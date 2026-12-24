
const searchInput = document.getElementById("searchInput");
const suggestionsBox = document.getElementById("suggestions");
const searchButton = document.getElementById("searchButton");
const message = document.getElementById("message");
const historyList = document.getElementById("historyList");
document.getElementById("clearHistory")
    .addEventListener("click", clearHistory);
let history = [];
let activeIndex = -1;
let currentResults = [];
let requestNumber = 0;

async function loadHistory() {
    try {
        const response = await fetch("/api/history");
        history = await response.json();
        updateHistory();
    } catch {
        message.textContent = "Could not load search history.";
    }
}

async function showSuggestions(query) {
    const request = ++requestNumber;
    suggestionsBox.innerHTML = "";
    activeIndex = -1;

    query = query.trim();

    if (!/^[a-zA-Z]{1,99}$/.test(query)) return;

    try {
        const response = await fetch(
            `/api/suggest?q=${encodeURIComponent(query)}`
        );

        if (!response.ok) throw new Error("Search failed");

        const results = await response.json();

        if (request !== requestNumber) return;

        currentResults = results;

        if (!results.length) {
            suggestionsBox.textContent = "No suggestions found.";
            return;
        }

        results.forEach((result, index) => {
            const item = document.createElement("div");

            item.className = "suggestion-item";
            item.textContent = result.word;

            item.addEventListener("click", () => {
                searchInput.value = result.word;
                performSearch();
            });

            suggestionsBox.appendChild(item);
        });

    } catch {
        message.textContent = "Unable to connect to SearchX.";
    }
}

function selectSuggestion(index) {
    const items = suggestionsBox.querySelectorAll(".suggestion-item");

    if (!items.length) return;

    activeIndex = Math.max(0, Math.min(index, items.length - 1));

    items.forEach((item, i) => {
        item.classList.toggle("active", i === activeIndex);
    });

    searchInput.value = currentResults[activeIndex].word;
}

async function performSearch() {
    const query = searchInput.value.trim().toLowerCase();

    suggestionsBox.innerHTML = "";
    ++requestNumber;

    if (!/^[a-z]{1,99}$/.test(query)) {
        message.textContent = "Please enter letters only.";
        return;
    }

    try {
        const response = await fetch("/api/search", {
            method: "POST",
            headers: {
                "Content-Type": "application/json"
            },
            body: JSON.stringify({ word: query })
        });

        const result = await response.json();

        if (!response.ok) {
            message.textContent = "No exact match found.";
            return;
        }

        message.textContent =
            `Found: ${result.word} | Popularity: ${result.popularity}`;

        await loadHistory();

    } catch {
        message.textContent = "Unable to connect to SearchX.";
    }
}

async function clearHistory() {
    try {
        const response = await fetch("/api/history/clear", {
            method: "POST"
        });

        if (!response.ok) throw new Error("Could not clear history");

        history = [];
        updateHistory();
        message.textContent = "Search history cleared!";
    } catch {
        message.textContent = "Unable to clear history.";
    }
}

function updateHistory() {
    historyList.innerHTML = "";

    if (!history.length) {
        const li = document.createElement("li");
        li.textContent = "No recent searches yet.";
        historyList.appendChild(li);
        return;
    }

    history.forEach(word => {
        const li = document.createElement("li");
        li.textContent = word;
        historyList.appendChild(li);
    });
}

searchInput.addEventListener("input", () => {
    message.textContent = "";
    showSuggestions(searchInput.value);
});

searchButton.addEventListener("click", performSearch);

searchInput.addEventListener("keydown", event => {
    if (event.key === "ArrowDown") {
        event.preventDefault();
        selectSuggestion(activeIndex + 1);
    }

    if (event.key === "ArrowUp") {
        event.preventDefault();
        selectSuggestion(activeIndex - 1);
    }

    if (event.key === "Enter") {
        event.preventDefault();

        if (activeIndex >= 0 && currentResults[activeIndex]) {
            searchInput.value = currentResults[activeIndex].word;
        }

        performSearch();
    }

    if (event.key === "Escape") {
        suggestionsBox.innerHTML = "";
    }
});

document.addEventListener("click", event => {
    if (!event.target.closest(".search-container")) {
        suggestionsBox.innerHTML = "";
    }
});

loadHistory();
