/* Silent one-bar visualization of FACT's capture-grid/swing rules.
 * No audio, MIDI, network or device emulation. */
(() => {
  "use strict";
  const bar = 384;
  // Illustrative non-musical timing data. Vertical bands separate overlapping events.
  const input = [
    {start: 13, len: 37, band: 0}, {start: 57, len: 23, band: 1},
    {start: 101, len: 39, band: 2}, {start: 175, len: 20, band: 1},
    {start: 222, len: 34, band: 0}, {start: 277, len: 17, band: 2},
    {start: 339, len: 32, band: 1}
  ];
  const quant = document.getElementById("quant"), swing = document.getElementById("swing");
  const captureGrid = document.getElementById("captureGrid"), swingValue = document.getElementById("swingValue");
  const status = document.getElementById("timingResult");
  const gridName = q => q ? "1/" + (bar / q) : "Off";
  const wrap = p => ((p % bar) + bar) % bar;
  const snap = (p, q) => q ? wrap(Math.floor((p + q / 2) / q) * q) : p;
  let stored = [], capturedQ = 24;
  function paint(id, notes) {
    const lane = document.getElementById(id);
    lane.replaceChildren();
    function part(start, len, band) {
      if (len <= 0) return;
      const note = document.createElement("span");
      note.className = "note";
      note.style.left = (100 * start / bar) + "%";
      note.style.width = (100 * len / bar) + "%";
      note.style.top = (11 + band * 17) + "px";
      lane.append(note);
    }
    for (const n of notes) {
      const first = Math.min(n.len,bar - n.start);
      part(n.start, first,n.band);
      part(0,n.len-first,n.band);
    }
  }
  function update() {
    const amount = Number(swing.value);
    const playback = stored.map(n => ({
      ...n, start: wrap(n.start + (Math.floor(n.start/n.groove) % 2 ? Math.floor(n.groove * amount / 200) : 0))
    }));
    paint("storedLane",stored);paint("playbackLane",playback);
    swingValue.textContent = amount + "%";
    captureGrid.textContent = gridName(capturedQ) + (capturedQ ? " grid" : " capture");
    status.textContent = "Recorded with Quant " + gridName(capturedQ) +
      ". Next capture: " + gridName(Number(quant.value)) + ". Swing " + amount +
      "% shifts only odd cells of the stored capture grid. " +
      (capturedQ === 0 ? "Off uses 1/16 for swing. " : "") +
      "Existing attack positions and durations stay unchanged until you capture again.";
  }
  function capture() {
    capturedQ = Number(quant.value);
    stored = input.map(n=>({...n,start:snap(n.start,capturedQ),groove:capturedQ || 24}));
    update();
  }
  paint("rawLane",input);
  document.getElementById("capture").addEventListener("click",capture);
  quant.addEventListener("change",update);
  swing.addEventListener("input",update);
  capture();
})();
