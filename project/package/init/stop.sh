#!/system/bin/sh

processName="ChannelManager"

busybox ps -ef | grep "bin/${processName}" | grep -v grep | grep -v stop
if [ $? -ne 0 ]; then
    echo "${processName} is stop already!"
else
    pkill -9 $processName
    sleep 1
    busybox ps -ef | grep "bin/${processName}" | grep -v grep | grep -v stop
    if [ $? -ne 0 ]; then
        echo "stop ${processName} success"
    else
        echo "stop ${processNmae} fail"
    fi
fi
