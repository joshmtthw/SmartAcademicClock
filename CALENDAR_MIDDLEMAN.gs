/**
 * CALENDAR_MIDDLEMAN.gs — CONFIRMED WORKING VERSION
 * ─────────────────────────────────────────────────────────────────────────
 * This is the version that correctly returned your full ~300-holiday list.
 * Deploy THIS exact code (redeploy the same Apps Script project, or update
 * GAS_ENDPOINT in web_pages.cpp if you create a new deployment).
 *
 * Holidays are a standalone feature — there is no "term start" dependency
 * here at all. Term start is set manually in the Semester tab.
 *
 * The critical line is `icalUrl.replace(/#/g, "%23")` below. An earlier
 * variant of this script (the one that added term-start keyword matching)
 * accidentally dropped that line, which is why it returned "holidays": []
 * — without it, Google's calendar URL gets truncated at the `#` and
 * UrlFetchApp silently fetches nothing useful.
 */

function doGet(e) {
  var out = ContentService.createTextOutput().setMimeType(ContentService.MimeType.JSON);
  var icalUrl = e.parameter.ical;

  if (!icalUrl) {
    out.setContent(JSON.stringify({ error: "Missing ?ical= parameter" }));
    return out;
  }

  // FIX: Re-encode the hashtag so the calendar URL doesn't get cut off!
  icalUrl = icalUrl.replace(/#/g, "%23");

  try {
    var responseText = UrlFetchApp.fetch(icalUrl, { muteHttpExceptions: true }).getContentText();
    var events = parseIcsEvents(responseText);

    // Format for the ESP32's /api/calendar/import endpoint
    var formattedEvents = events.map(function (ev) {
      var y = ev.start.getFullYear();
      var m = ("0" + (ev.start.getMonth() + 1)).slice(-2);
      var d = ("0" + ev.start.getDate()).slice(-2);
      return {
        start: y + "-" + m + "-" + d,
        type: 0, // 0 = CT_HOLIDAY in the C++ code
        title: (ev.summary || "Holiday").substring(0, 39) // caps at 40 chars (HOLIDAY_TITLE_MAX)
      };
    });

    out.setContent(JSON.stringify({ replace: true, events: formattedEvents }));
    return out;

  } catch (err) {
    out.setContent(JSON.stringify({ error: "Fetch failed: " + err.message }));
    return out;
  }
}

function parseIcsEvents(text) {
  var lines = text.replace(/\r\n/g, "\n").split("\n");
  var events = [];
  var cur = null;

  for (var i = 0; i < lines.length; i++) {
    var line = lines[i].trim();
    if (line === "BEGIN:VEVENT") { cur = {}; continue; }
    if (line === "END:VEVENT") { if (cur && cur.start) events.push(cur); cur = null; continue; }
    if (!cur) continue;

    if (line.indexOf("SUMMARY:") === 0) {
      cur.summary = line.substring("SUMMARY:".length);
    } else if (line.indexOf("DTSTART") === 0) {
      var dateMatch = line.match(/\d{8}/);
      if (dateMatch) {
        var val = dateMatch[0];
        cur.start = new Date(
          parseInt(val.substring(0, 4), 10),
          parseInt(val.substring(4, 6), 10) - 1,
          parseInt(val.substring(6, 8), 10)
        );
      }
    }
  }
  return events;
}
