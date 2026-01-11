#!/system/bin/sh

PROCESS_NAME="ChannelManager"
LOG_HOME="/data/log/${PROCESS_NAME}"
BASEDIR=$(dirname $0)
RUN_PARAMTER="aircraft"

busybox ps -ef | grep ${PROCESS_NAME} | grep -v grep | grep -v start
if [ $? -ne 0 ]; then
    if [ ! -d ${LOG_HOME} ]; then
        mkdir -p ${LOG_HOME}
    fi

    cd $BASEDIR
    chmod a+x ./bin/${PROCESS_NAME}
    nohup ./bin/${PROCESS_NAME} $RUN_PARAMTER &> ${LOG_HOME}/${PROCESS_NAME}_run.log &
    sleep 1

    busybox ps -ef | grep ${PROCESS_NAME} | grep -v grep | grep -v start
    if [ $? -ne 0 ]; then
        echo "start ${PROCESS_NAME} fail"
    else
        echo "start ${PROCESS_NAME} success"
    fi
else
    echo "${PROCESS_NAME} is running already!"
fi
