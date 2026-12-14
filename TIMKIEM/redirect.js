document.addEventListener("DOMContentLoaded", function () {
    const body = document.body;
    const targetUrl = body.getAttribute("data-target-url");
    const totalSeconds = parseInt(body.getAttribute("data-seconds"), 10) || 3;

    if (!targetUrl) return;

    let timeLeft = totalSeconds;
    const countdownNumEl = document.getElementById("countdownNum");
    const inlineSecEl = document.getElementById("inlineSec");
    const progressRing = document.getElementById("progressRing");
    const urlDisplayEl = document.getElementById("urlDisplay");
    const quickLinkBtn = document.getElementById("quickLinkBtn");

    // Tự động điền link vào hộp hiển thị và nút bấm nếu chưa gán thủ công
    if (urlDisplayEl && !urlDisplayEl.textContent.trim()) {
        urlDisplayEl.textContent = targetUrl;
    }
    if (quickLinkBtn) {
        quickLinkBtn.setAttribute("href", targetUrl);
    }
    if (countdownNumEl) countdownNumEl.textContent = timeLeft;
    if (inlineSecEl) inlineSecEl.textContent = timeLeft;

    const circumference = 2 * Math.PI * 50; // ~314.159
    if (progressRing) {
        progressRing.style.strokeDasharray = circumference;
        progressRing.style.strokeDashoffset = 0;

        requestAnimationFrame(() => {
            progressRing.style.strokeDashoffset = circumference / totalSeconds;
        });
    }

    const timer = setInterval(() => {
        timeLeft--;

        if (timeLeft > 0) {
            if (countdownNumEl) countdownNumEl.textContent = timeLeft;
            if (inlineSecEl) inlineSecEl.textContent = timeLeft;
            if (progressRing) {
                const offset = circumference * ((totalSeconds - timeLeft + 1) / totalSeconds);
                progressRing.style.strokeDashoffset = Math.min(offset, circumference);
            }
        } else {
            clearInterval(timer);
            if (countdownNumEl) countdownNumEl.textContent = "0";
            if (inlineSecEl) inlineSecEl.textContent = "0";
            if (progressRing) progressRing.style.strokeDashoffset = circumference;
            window.location.replace(targetUrl);
        }
    }, 1000);
});
