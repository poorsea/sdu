#!/system/bin/sh

processName="ChannelManager"

PID=`busybox ps -ef | grep ${processName} | grep -v grep | grep -v stop | awk '{print $1}'`
if [[ $PID == "" ]]; then
    echo "${processName} is stop already!"
else
    kill -9 $PID
    sleep 1
    busybox ps -ef | grep ${processName} | grep -v grep | grep -v stop
    if [ $? -ne 0 ]; then
        echo "stop ${processName} success"
    else
        echo "stop ${processNmae} fail"
    fi
fi
