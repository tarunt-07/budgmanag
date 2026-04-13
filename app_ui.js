(function() {
  var Module = window.Module = window.Module || {};
  var mentorBindings = {};
  var domReady = false;
  var runtimeReady = false;
  var refs = {};

  function escapeHtml(value) {
    return String(value)
      .replace(/&/g, "&amp;")
      .replace(/</g, "&lt;")
      .replace(/>/g, "&gt;")
      .replace(/"/g, "&quot;")
      .replace(/'/g, "&#39;");
  }

  function injectStyles() {
    if (document.getElementById("mentor-dashboard-style")) {
      return;
    }

    var style = document.createElement("style");
    style.id = "mentor-dashboard-style";
    style.textContent =
      "body{margin:0;font-family:'Aptos','Segoe UI','Trebuchet MS',sans-serif;background:linear-gradient(180deg,#f6efe2 0%,#edf6f4 48%,#f7f2e9 100%);color:#17212b;}" +
      "#emscripten_logo,.spinner,#status,#controls,.emscripten_border,.emscripten,#output{display:none !important;}" +
      "#mentor-app{min-height:100vh;padding:24px;box-sizing:border-box;}" +
      ".mentor-shell{max-width:1220px;margin:0 auto;display:grid;gap:24px;}" +
      ".mentor-hero,.mentor-card,.mentor-output{background:rgba(255,250,244,0.9);border:1px solid rgba(23,33,43,0.08);box-shadow:0 20px 60px rgba(23,33,43,0.08);border-radius:28px;}" +
      ".mentor-hero{padding:28px;background:linear-gradient(135deg,rgba(255,249,240,0.98),rgba(229,245,240,0.95));}" +
      ".mentor-topbar{display:flex;flex-wrap:wrap;justify-content:space-between;gap:12px;margin-bottom:18px;}" +
      ".mentor-chip{display:inline-flex;align-items:center;gap:10px;padding:10px 14px;border-radius:999px;background:rgba(255,255,255,0.72);border:1px solid rgba(23,33,43,0.08);font-size:0.92rem;color:#4f5f6d;}" +
      ".mentor-chip strong{color:#17212b;}" +
      ".mentor-title{margin:0;font-size:clamp(2.1rem,4.3vw,4rem);line-height:0.95;letter-spacing:-0.04em;}" +
      ".mentor-subtitle{margin:14px 0 0;font-size:1rem;font-weight:800;letter-spacing:0.08em;color:#0f766e;text-transform:uppercase;}" +
      ".mentor-intro{margin:16px 0 0;max-width:64ch;font-size:1rem;line-height:1.75;color:#566774;}" +
      ".mentor-metrics{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:12px;margin-top:22px;}" +
      ".mentor-metric{padding:16px;border-radius:18px;background:rgba(255,255,255,0.72);border:1px solid rgba(23,33,43,0.08);}" +
      ".mentor-metric strong{display:block;font-size:1.2rem;margin-bottom:4px;}" +
      ".mentor-grid{display:grid;grid-template-columns:minmax(0,1.2fr) minmax(320px,0.8fr);gap:24px;}" +
      ".mentor-card{padding:24px;}" +
      ".mentor-card h2,.mentor-output h2{margin:0 0 10px;font-size:1.35rem;letter-spacing:-0.03em;}" +
      ".mentor-card p.section-copy{margin:0 0 18px;color:#5c6d7a;line-height:1.7;}" +
      ".mentor-fields{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:14px;}" +
      ".mentor-field{display:grid;gap:8px;}" +
      ".mentor-field label{font-weight:700;font-size:0.92rem;color:#30404c;}" +
      ".mentor-field input,.mentor-field select{width:100%;padding:12px 14px;border-radius:14px;border:1px solid rgba(23,33,43,0.14);background:#fffdfa;font:inherit;box-sizing:border-box;}" +
      ".mentor-inline{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:14px;margin-top:16px;}" +
      ".mentor-check{display:flex;align-items:center;gap:10px;margin-top:14px;color:#4f5f6d;font-size:0.95rem;}" +
      ".mentor-actions{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:12px;}" +
      ".mentor-actions button,.mentor-toolbar button,.report-download{padding:13px 16px;border:none;border-radius:14px;background:linear-gradient(135deg,#0f766e 0%,#115e59 100%);color:#fff;font:inherit;font-weight:700;cursor:pointer;box-shadow:0 14px 24px rgba(15,118,110,0.18);}" +
      ".mentor-actions button.secondary,.mentor-toolbar button.secondary{background:#fff;border:1px solid rgba(23,33,43,0.12);color:#17212b;box-shadow:none;}" +
      ".mentor-actions button:disabled,.mentor-toolbar button:disabled{opacity:0.6;cursor:not-allowed;}" +
      ".mentor-stack{display:grid;gap:14px;}" +
      ".mentor-output{padding:24px;}" +
      ".mentor-output-top{display:flex;flex-wrap:wrap;justify-content:space-between;gap:12px;align-items:flex-start;margin-bottom:16px;}" +
      ".mentor-status{display:inline-flex;align-items:center;gap:10px;padding:10px 14px;border-radius:999px;font-size:0.92rem;font-weight:700;}" +
      ".mentor-status.loading{background:#fff2d8;color:#8a5b08;}" +
      ".mentor-status.ready{background:#daf4ef;color:#0f5f57;}" +
      ".mentor-status.error{background:#fde2e2;color:#b42318;}" +
      ".mentor-message{padding:14px 16px;border-radius:16px;font-weight:600;line-height:1.6;margin-bottom:16px;}" +
      ".mentor-message.ok{background:#daf4ef;color:#0f5f57;}" +
      ".mentor-message.error{background:#fde2e2;color:#b42318;}" +
      ".mentor-table-wrap{overflow:auto;border:1px solid rgba(23,33,43,0.08);border-radius:18px;background:#fffdfa;}" +
      ".mentor-table{width:100%;border-collapse:collapse;min-width:720px;}" +
      ".mentor-table th,.mentor-table td{padding:14px 16px;text-align:left;border-bottom:1px solid rgba(23,33,43,0.08);}" +
      ".mentor-table th{background:#f5faf8;color:#30404c;font-size:0.92rem;text-transform:uppercase;letter-spacing:0.05em;}" +
      ".mentor-table tbody tr:hover{background:#f8fcfb;}" +
      ".mentor-stats{display:grid;grid-template-columns:repeat(auto-fit,minmax(180px,1fr));gap:14px;}" +
      ".mentor-stat{padding:18px;border-radius:18px;background:#fffdfa;border:1px solid rgba(23,33,43,0.08);}" +
      ".mentor-stat span{display:block;color:#60717e;font-size:0.92rem;margin-bottom:8px;}" +
      ".mentor-stat strong{font-size:1.35rem;letter-spacing:-0.03em;}" +
      ".mentor-report{padding:18px;border-radius:18px;background:#17212b;color:#e8f4f1;overflow:auto;white-space:pre-wrap;line-height:1.6;}" +
      ".mentor-toolbar{display:flex;flex-wrap:wrap;gap:12px;margin-top:14px;}" +
      ".mentor-note{padding:16px;border-radius:18px;background:rgba(15,118,110,0.08);color:#51616e;line-height:1.7;}" +
      ".mentor-note strong{color:#0f5f57;}" +
      "@media (max-width:960px){.mentor-grid{grid-template-columns:1fr;}.mentor-actions,.mentor-fields,.mentor-inline,.mentor-metrics{grid-template-columns:1fr 1fr;}}" +
      "@media (max-width:720px){#mentor-app{padding:14px;}.mentor-hero,.mentor-card,.mentor-output{padding:18px;}.mentor-actions,.mentor-fields,.mentor-inline,.mentor-metrics{grid-template-columns:1fr;}.mentor-actions button,.mentor-toolbar button,.report-download{width:100%;}}";
    document.head.appendChild(style);
  }

  function buildUi() {
    if (refs.root) {
      return;
    }

    injectStyles();
    document.title = "Smart Student Performance System - Browser GUI";

    var app = document.createElement("div");
    app.id = "mentor-app";
    app.innerHTML =
      "<div class='mentor-shell'>" +
        "<section class='mentor-hero'>" +
          "<div class='mentor-topbar'>" +
            "<div class='mentor-chip'><strong>Smart Student Performance System</strong></div>" +
            "<div id='runtimeStatus' class='mentor-status loading'>Loading WebAssembly runtime...</div>" +
          "</div>" +
          "<h1 class='mentor-title'>Mentor Dashboard</h1>" +
          "<p class='mentor-subtitle'>DA2 C++ Mini Project</p>" +
          "<p class='mentor-intro'>This browser dashboard uses the original C++ student management logic through WebAssembly wrappers. Every add, search, update, delete, report, sort, and filter action runs through the C++ Student and StudentManager classes instead of browser prompts or terminal-style input.</p>" +
          "<div class='mentor-metrics'>" +
            "<div class='mentor-metric'><strong>WASM GUI</strong><span>No prompt() or cin-based browser flow</span></div>" +
            "<div class='mentor-metric'><strong>15 Actions</strong><span>CRUD, reports, sorting, filtering, export</span></div>" +
            "<div class='mentor-metric'><strong>C++ Core</strong><span>StudentManager stays in charge of data logic</span></div>" +
          "</div>" +
        "</section>" +
        "<div class='mentor-grid'>" +
          "<section class='mentor-card'>" +
            "<h2>Student Form</h2>" +
            "<p class='section-copy'>Fill the core student fields once, then use the action buttons below. The update button changes marks for the selected registration number. Delete uses the confirmation checkbox instead of a browser dialog.</p>" +
            "<div class='mentor-fields'>" +
              "<div class='mentor-field'><label for='regNo'>RegNo</label><input id='regNo' type='text' placeholder='22DA001'></div>" +
              "<div class='mentor-field'><label for='studentName'>Name</label><input id='studentName' type='text' placeholder='Student name'></div>" +
              "<div class='mentor-field'><label for='cat1'>CAT1</label><input id='cat1' type='number' min='0' max='100' placeholder='0 - 100'></div>" +
              "<div class='mentor-field'><label for='cat2'>CAT2</label><input id='cat2' type='number' min='0' max='100' placeholder='0 - 100'></div>" +
              "<div class='mentor-field'><label for='fat'>FAT</label><input id='fat' type='number' min='0' max='100' placeholder='0 - 100'></div>" +
              "<div class='mentor-field'><label for='gradeFilter'>Grade Filter</label><select id='gradeFilter'><option value='A'>A</option><option value='B'>B</option><option value='C'>C</option><option value='Fail'>Fail</option></select></div>" +
            "</div>" +
            "<div class='mentor-inline'>" +
              "<div class='mentor-field'><label for='threshold'>Above Threshold</label><input id='threshold' type='number' min='0' max='100' step='0.01' placeholder='Average threshold'></div>" +
              "<div class='mentor-field'><label for='helpText'>Quick Note</label><input id='helpText' type='text' value='C++ logic drives all actions' readonly></div>" +
            "</div>" +
            "<label class='mentor-check'><input id='confirmDelete' type='checkbox'> I confirm student deletion</label>" +
          "</section>" +
          "<section class='mentor-card mentor-stack'>" +
            "<div>" +
              "<h2>Dashboard Actions</h2>" +
              "<p class='section-copy'>Use these controls to run the browser GUI through exported C++ wrapper functions.</p>" +
            "</div>" +
            "<div class='mentor-actions'>" +
              "<button data-action='add'>Add Student</button>" +
              "<button data-action='search' class='secondary'>Search</button>" +
              "<button data-action='update'>Update</button>" +
              "<button data-action='delete' class='secondary'>Delete</button>" +
              "<button data-action='display'>Display All</button>" +
              "<button data-action='topper' class='secondary'>Topper</button>" +
              "<button data-action='statistics'>Statistics</button>" +
              "<button data-action='distribution' class='secondary'>Grade Distribution</button>" +
              "<button data-action='sortRegNo'>Sort by RegNo</button>" +
              "<button data-action='sortName' class='secondary'>Sort by Name</button>" +
              "<button data-action='sortTotal'>Sort by Total</button>" +
              "<button data-action='filterGrade' class='secondary'>Filter by Grade</button>" +
              "<button data-action='passFail'>Pass/Fail Summary</button>" +
              "<button data-action='threshold' class='secondary'>Above Threshold</button>" +
              "<button data-action='export'>Export Summary Report</button>" +
            "</div>" +
            "<div class='mentor-note'><strong>Browser mode:</strong> no stdin shell, no prompt-based input, and no terminal menu loop. The output panel below shows live results from the WebAssembly-backed C++ logic.</div>" +
          "</section>" +
        "</div>" +
        "<section class='mentor-output'>" +
          "<div class='mentor-output-top'>" +
            "<div><h2 id='resultTitle'>Output Panel</h2><p id='resultSubtitle' class='section-copy'>Runtime is loading. The latest C++ response will appear here.</p></div>" +
          "</div>" +
          "<div id='resultMessage'></div>" +
          "<div id='resultBody'></div>" +
        "</section>" +
      "</div>";

    document.body.appendChild(app);

    refs.root = app;
    refs.status = document.getElementById("runtimeStatus");
    refs.resultTitle = document.getElementById("resultTitle");
    refs.resultSubtitle = document.getElementById("resultSubtitle");
    refs.resultMessage = document.getElementById("resultMessage");
    refs.resultBody = document.getElementById("resultBody");

    Array.prototype.slice.call(document.querySelectorAll(".mentor-actions button")).forEach(function(button) {
      button.disabled = true;
      button.addEventListener("click", function() {
        handleAction(button.getAttribute("data-action"));
      });
    });

    domReady = true;
    renderMessage({
      ok: true,
      title: "Output Panel",
      message: "Waiting for the WebAssembly runtime to finish loading."
    });
  }

  function setButtonsEnabled(enabled) {
    Array.prototype.slice.call(document.querySelectorAll(".mentor-actions button")).forEach(function(button) {
      button.disabled = !enabled;
    });
  }

  function updateRuntimeStatus(text, mode) {
    if (!refs.status) {
      return;
    }

    refs.status.className = "mentor-status " + mode;
    refs.status.textContent = text;
  }

  function fieldValue(id) {
    var element = document.getElementById(id);
    return element ? element.value.trim() : "";
  }

  function numberValue(id, label) {
    var raw = fieldValue(id);
    if (raw === "") {
      return { ok: false, message: label + " is required." };
    }

    var value = Number(raw);
    if (!Number.isFinite(value) || value < 0 || value > 100) {
      return { ok: false, message: label + " must be between 0 and 100." };
    }

    return { ok: true, value: value };
  }

  function studentPayload(requireName) {
    var regNo = fieldValue("regNo");
    var name = fieldValue("studentName");
    var cat1 = numberValue("cat1", "CAT1");
    var cat2 = numberValue("cat2", "CAT2");
    var fat = numberValue("fat", "FAT");

    if (!regNo) {
      renderMessage({ ok: false, title: "Validation", message: "RegNo is required." });
      return null;
    }
    if (requireName && !name) {
      renderMessage({ ok: false, title: "Validation", message: "Name is required for this action." });
      return null;
    }
    if (!cat1.ok || !cat2.ok || !fat.ok) {
      renderMessage({ ok: false, title: "Validation", message: (!cat1.ok && cat1.message) || (!cat2.ok && cat2.message) || fat.message });
      return null;
    }

    return [regNo, name, cat1.value, cat2.value, fat.value];
  }

  function ensureRuntime() {
    if (!runtimeReady) {
      renderMessage({ ok: false, title: "Runtime", message: "WebAssembly is still loading. Please wait a moment." });
      return false;
    }
    return true;
  }

  function callBinding(name, args) {
    if (!ensureRuntime()) {
      return;
    }

    try {
      var raw = mentorBindings[name].apply(null, args || []);
      var payload = JSON.parse(raw);
      renderPayload(payload);
    } catch (error) {
      renderMessage({ ok: false, title: "Runtime Error", message: error.message || "Unexpected browser integration error." });
    }
  }

  function renderMessage(payload) {
    if (!refs.resultTitle) {
      return;
    }

    refs.resultTitle.textContent = payload.title || "Output Panel";
    refs.resultSubtitle.textContent = payload.message || "";
    refs.resultMessage.innerHTML =
      "<div class='mentor-message " + (payload.ok ? "ok" : "error") + "'>" +
      escapeHtml(payload.message || "") +
      "</div>";
    refs.resultBody.innerHTML = "";
  }

  function renderStudents(payload) {
    refs.resultTitle.textContent = payload.title || "Students";
    refs.resultSubtitle.textContent = payload.message || "";
    refs.resultMessage.innerHTML =
      "<div class='mentor-message " + (payload.ok ? "ok" : "error") + "'>" +
      escapeHtml(payload.message || "") +
      "</div>";

    var students = Array.isArray(payload.students) ? payload.students : [];
    if (!students.length) {
      refs.resultBody.innerHTML = "<div class='mentor-note'>No student rows to display for this result.</div>";
      return;
    }

    var rows = students.map(function(student) {
      return "<tr>" +
        "<td>" + escapeHtml(student.regNo) + "</td>" +
        "<td>" + escapeHtml(student.name) + "</td>" +
        "<td>" + escapeHtml(student.cat1) + "</td>" +
        "<td>" + escapeHtml(student.cat2) + "</td>" +
        "<td>" + escapeHtml(student.fat) + "</td>" +
        "<td>" + escapeHtml(student.total) + "</td>" +
        "<td>" + escapeHtml(student.average) + "</td>" +
        "<td>" + escapeHtml(student.grade) + "</td>" +
        "</tr>";
    }).join("");

    refs.resultBody.innerHTML =
      "<div class='mentor-table-wrap'>" +
        "<table class='mentor-table'>" +
          "<thead><tr><th>RegNo</th><th>Name</th><th>CAT1</th><th>CAT2</th><th>FAT</th><th>Total</th><th>Average</th><th>Grade</th></tr></thead>" +
          "<tbody>" + rows + "</tbody>" +
        "</table>" +
      "</div>";
  }

  function renderStats(payload) {
    refs.resultTitle.textContent = payload.title || "Summary";
    refs.resultSubtitle.textContent = payload.message || "";
    refs.resultMessage.innerHTML =
      "<div class='mentor-message " + (payload.ok ? "ok" : "error") + "'>" +
      escapeHtml(payload.message || "") +
      "</div>";

    var items = Array.isArray(payload.items) ? payload.items : [];
    refs.resultBody.innerHTML =
      "<div class='mentor-stats'>" +
      items.map(function(item) {
        return "<div class='mentor-stat'><span>" + escapeHtml(item.label) + "</span><strong>" + escapeHtml(item.value) + "</strong></div>";
      }).join("") +
      "</div>";
  }

  function renderReport(payload) {
    refs.resultTitle.textContent = payload.title || "Summary Report";
    refs.resultSubtitle.textContent = payload.message || "";
    refs.resultMessage.innerHTML =
      "<div class='mentor-message " + (payload.ok ? "ok" : "error") + "'>" +
      escapeHtml(payload.message || "") +
      "</div>";

    refs.resultBody.innerHTML =
      "<div class='mentor-report'>" + escapeHtml(payload.report || "") + "</div>" +
      "<div class='mentor-toolbar'><button id='downloadReportButton' class='report-download'>Download summary_report.txt</button></div>";

    var downloadButton = document.getElementById("downloadReportButton");
    if (downloadButton) {
      downloadButton.addEventListener("click", function() {
        var blob = new Blob([payload.report || ""], { type: "text/plain;charset=utf-8" });
        var url = URL.createObjectURL(blob);
        var link = document.createElement("a");
        link.href = url;
        link.download = payload.fileName || "summary_report.txt";
        link.click();
        URL.revokeObjectURL(url);
      });
    }
  }

  function renderPayload(payload) {
    if (!payload || !payload.type) {
      renderMessage({ ok: false, title: "Output", message: "Invalid response from the C++ layer." });
      return;
    }

    if (payload.type === "students") {
      renderStudents(payload);
      return;
    }
    if (payload.type === "stats") {
      renderStats(payload);
      return;
    }
    if (payload.type === "report") {
      renderReport(payload);
      return;
    }

    renderMessage(payload);
  }

  function handleAction(action) {
    if (action === "add") {
      var addArgs = studentPayload(true);
      if (addArgs) {
        callBinding("add", addArgs);
      }
      return;
    }

    if (action === "search") {
      var searchReg = fieldValue("regNo");
      if (!searchReg) {
        renderMessage({ ok: false, title: "Validation", message: "RegNo is required to search." });
        return;
      }
      callBinding("search", [searchReg]);
      return;
    }

    if (action === "update") {
      var updateArgs = studentPayload(false);
      if (updateArgs) {
        callBinding("update", updateArgs);
      }
      return;
    }

    if (action === "delete") {
      var deleteReg = fieldValue("regNo");
      if (!deleteReg) {
        renderMessage({ ok: false, title: "Validation", message: "RegNo is required to delete." });
        return;
      }
      callBinding("deleteStudent", [deleteReg, document.getElementById("confirmDelete").checked ? 1 : 0]);
      return;
    }

    if (action === "display") {
      callBinding("displayAll", []);
      return;
    }
    if (action === "topper") {
      callBinding("topper", []);
      return;
    }
    if (action === "statistics") {
      callBinding("statistics", []);
      return;
    }
    if (action === "distribution") {
      callBinding("distribution", []);
      return;
    }
    if (action === "sortRegNo") {
      callBinding("sortRegNo", []);
      return;
    }
    if (action === "sortName") {
      callBinding("sortName", []);
      return;
    }
    if (action === "sortTotal") {
      callBinding("sortTotal", []);
      return;
    }
    if (action === "filterGrade") {
      callBinding("filterGrade", [fieldValue("gradeFilter")]);
      return;
    }
    if (action === "passFail") {
      callBinding("passFail", []);
      return;
    }
    if (action === "threshold") {
      var threshold = fieldValue("threshold");
      if (threshold === "") {
        renderMessage({ ok: false, title: "Validation", message: "Enter a threshold between 0 and 100." });
        return;
      }
      callBinding("threshold", [Number(threshold)]);
      return;
    }
    if (action === "export") {
      callBinding("exportReport", []);
    }
  }

  function setupBindings() {
    mentorBindings.add = Module.cwrap("ui_add_student", "string", ["string", "string", "number", "number", "number"]);
    mentorBindings.search = Module.cwrap("ui_search_student", "string", ["string"]);
    mentorBindings.update = Module.cwrap("ui_update_student", "string", ["string", "string", "number", "number", "number"]);
    mentorBindings.deleteStudent = Module.cwrap("ui_delete_student", "string", ["string", "number"]);
    mentorBindings.displayAll = Module.cwrap("ui_display_all_students", "string", []);
    mentorBindings.topper = Module.cwrap("ui_show_topper", "string", []);
    mentorBindings.statistics = Module.cwrap("ui_show_class_statistics", "string", []);
    mentorBindings.distribution = Module.cwrap("ui_show_grade_distribution", "string", []);
    mentorBindings.sortRegNo = Module.cwrap("ui_sort_by_regno", "string", []);
    mentorBindings.sortName = Module.cwrap("ui_sort_by_name", "string", []);
    mentorBindings.sortTotal = Module.cwrap("ui_sort_by_total", "string", []);
    mentorBindings.filterGrade = Module.cwrap("ui_filter_by_grade", "string", ["string"]);
    mentorBindings.passFail = Module.cwrap("ui_pass_fail_summary", "string", []);
    mentorBindings.threshold = Module.cwrap("ui_students_above_threshold", "string", ["number"]);
    mentorBindings.exportReport = Module.cwrap("ui_export_summary_report", "string", []);
  }

  function runtimeInitialized() {
    runtimeReady = true;
    setupBindings();
    setButtonsEnabled(true);
    updateRuntimeStatus("C++ / WebAssembly ready", "ready");
    callBinding("displayAll", []);
  }

  function boot() {
    buildUi();
    updateRuntimeStatus("Loading WebAssembly runtime...", "loading");
  }

  var previousOnRuntimeInitialized = Module.onRuntimeInitialized;
  Module.onRuntimeInitialized = function() {
    if (typeof previousOnRuntimeInitialized === "function") {
      previousOnRuntimeInitialized();
    }
    runtimeInitialized();
  };

  if (document.readyState === "loading") {
    document.addEventListener("DOMContentLoaded", boot);
  } else {
    boot();
  }
})();
