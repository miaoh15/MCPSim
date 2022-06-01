#!/bin/bash
source ~/.bashrc
##############################################
########### global parameters ################
##############################################
# mac file directory
mac_dir=./mac
# mac number
mac_num=50
# threadnum
threadnum=10
##############################################
########### calculate parameters #############
##############################################
# unit mm
thickness=0.24
# unit V/m 1000V/0.24mm
field=3333333
# max track
track=-1
rootseed=-1
g4seed=-1
root_name=mydata.root
beamNo=1

echo "##############################################"
printf "%-25s %d\n" "mac files:" $mac_num
printf "%-25s %d\n" "thread number:" $threadnum
printf "%-25s %.2f\n" "thickness:" $thickness
printf "%-25s %.2f\n" "field:" $field
printf "%-25s %d\n" "max track:" $track
printf "%-25s %d\n" "root seed:" $rootseed 
printf "%-25s %d\n" "g4seed:" $g4seed
printf "%-25s %d\n" "beamOn:" $beamOn 
echo "##############################################"

generate_mac()
{
    if [ $# -eq 7 ]
    then 
        echo "/mypar/thickness $1 mm"
        echo "/mypar/electric $2 V/m"
        echo "/mypar/track $3"
        echo "/process/rootseed $4"
        echo "/process/g4seed $5"
        echo "/process/rootname $6"
        echo "/run/initialize"
        echo "/run/beamOn $7"
        return 0
    else
        echo "Parameter is wrong!!"
        return 1
    fi
}

pid_of_process()
{
    local pid
    if [ $# -eq 1 ]
    then
        pid=`ps -aux | grep $1 | grep -v grep | gawk '{print $2}'`
        if [ -n "${pid}" ]
        then
            echo ${pid}
        else
            # 代表不存在该进程
            echo -1
        fi
        return 0
    else
        echo "Parameter is wrong!!"
        return 1
    fi
}

get_process_status()
{
    if [ $# -eq 1 ]
    then
        if [ `ps -o etime -p $1 | wc -l` -eq 2 ]
        then
            echo `ps -o etime -p $1 | sed -E -n '/:[[:digit:]]+/p'`
        else
            # 代表进程结束
            echo complete
        fi
        return 0
    else
        echo "Parameter is wrong!!"
        return 1
    fi
}

update_status()
{
    local pid_set
    local status
    if [ -e status.log ]
    then
        pid_set=`cat status.log | grep -v complete | gawk '{print $1}'`
        for ipid in ${pid_set}
        do
            status=`get_process_status $ipid`
            if [ "${status}" = "complete" ]
            then
                sed -E -i "/$ipid/s/([[:digit:]]+-)*[[:digit:]]*:[[:digit:]]+:*[[:digit:]]+/complete/g" status.log
            else
                sed -E -i "/$ipid/s/([[:digit:]]+-)*[[:digit:]]*:[[:digit:]]+:*[[:digit:]]+/${status}/g" status.log
            fi
        done
    fi
    if [ $# -eq 1 ]
    then
        local the_pid=`pid_of_process $1`
        printf "%-12s %-25s %-10s\n" "${the_pid}" $1 "00:00:00" >> status.log
        return 0
    else
        return 0
    fi
}



for((i=0;i<$mac_num;i++))
do
    if [ ! -d $mac_dir ]
    then
		mkdir $mac_dir
	fi
	num=`echo $i | gawk '{printf("%05d\n",$0)}'`
	generate_mac $thickness $field $track $rootseed $g4seed data_40_1_${num}.root $beamNo > $mac_dir/run_${num}.mac
done


for mac_name in $mac_dir/*mac
do
    $1 $mac_name > /dev/null 2>&1 &
    update_status $mac_name
    sleep 1s
    echo $1 $mac_name begining...
    while [ "`ps -aux | grep -E "$1.*mac" | grep -v grep | wc -l`" -gt $threadnum ]
    do
        update_status
        sleep 10s
    done
done
