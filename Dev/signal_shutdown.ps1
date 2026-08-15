$e = [System.Threading.EventWaitHandle]::OpenExisting("Global\SleeperShutdown")
$e.Set()
$e.Dispose()
