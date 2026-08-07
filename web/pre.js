Module.preRun = Module.preRun || [];
Module.preRun.push(function () {
  if (typeof FS === "undefined" || typeof IDBFS === "undefined") {
    console.warn("Persistent browser storage is unavailable");
    return;
  }

  try {
    if (!FS.analyzePath("/save").exists) {
      FS.mkdir("/save");
    }
    FS.mount(IDBFS, {}, "/save");
  } catch (error) {
    console.warn("Could not mount Defocus save storage", error);
    return;
  }

  addRunDependency("defocus-idbfs");
  FS.syncfs(true, function (error) {
    if (error) {
      console.warn("Could not restore the Defocus save", error);
    }
    Module.__defocusPersistenceReady = !error;
    removeRunDependency("defocus-idbfs");
  });
});
