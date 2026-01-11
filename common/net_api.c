#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <sys/select.h>
#include <sys/poll.h>
#include <fcntl.h>
#include <unistd.h>
#include <net/if.h>
#include <netinet/tcp.h>

#include <sys/ioctl.h>


#include "net_api.h"

#ifndef IN_IS_ADDR_MULTICAST
#define IN_IS_ADDR_MULTICAST(a)    ((((in_addr_t)(a)) & 0xf0000000) == 0xe0000000)
#endif

#ifndef IN6_IS_ADDR_MULTICAST
#define IN6_IS_ADDR_MULTICAST(a) ((a)->s6_addr[0] == 0xff)
#endif

#define DBG(fmt, args...) printf("[%s-%s()-%d] "fmt, __FILE__, __FUNCTION__, __LINE__, ##args)


int net_socket(net_sockfd_t* sockobj, int domain, int type)
{
    net_sock_fd(sockobj) = socket(domain, type, 0);
    if (net_sock_fd(sockobj) < 0) {
        DBG("socket : %s\n", strerror(errno));
        return -1;
    }
    return net_sock_fd(sockobj);
}

int net_bind(net_sockfd_t* sockobj,  char *ip, unsigned short port)
{
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    if (NULL == ip) {
        addr.sin_addr.s_addr = INADDR_ANY;
    } else {
        inet_pton(AF_INET, ip, &addr.sin_addr);
    }

    int iret = bind(net_sock_fd(sockobj), (struct sockaddr*)&addr, sizeof(struct sockaddr_in));
    if (iret < 0) {
        DBG("bind : %s\n", strerror(errno));
    }

    return iret;
}

int net_listen(net_sockfd_t* sockobj, int num)
{
    if (listen(net_sock_fd(sockobj), num) < 0) {
        DBG("listen : %s\n", strerror(errno));
        return -1;
    }

    return 0;
}

int net_accept(net_sockfd_t* sockobj, net_sockfd_t* sock_conn)
{
    socklen_t len = sizeof(struct sockaddr_storage);
    if ((sock_conn->sockfd = accept(net_sock_fd(sockobj),
                                    (struct sockaddr *)&sock_conn->remote_addr, &len)) < 0) {
        //DBG("accept : %s\n", strerror(errno));
        return -1;
    }

    return sock_conn->sockfd;
}

int net_connect_domain(net_sockfd_t* sockobj, char* local_domain)
{
    int iret = -1;
    struct sockaddr_un addr;
    addr.sun_family = AF_UNIX;
    strcpy(addr.sun_path, local_domain);
    if ((iret = connect(net_sock_fd(sockobj), (struct sockaddr*)&addr, sizeof(struct sockaddr_un))) != 0) {
        //DBG("connect() error (local domain: %s\n", local_domain);
        return -1;
    }

    return iret;
}

int net_recv_timedwait(net_sockfd_t * sockobj, const void *buf, size_t count, int milliseconds)
{
    int n;

    int ret = net_wait_readable(sockobj->sockfd, milliseconds);
    if (ret <= 0)
        return ret;
    n = net_recv(sockobj, (void*)buf, count);
    return n;
}

int net_connect(net_sockfd_t* sockobj, char* remote_addr, unsigned short remote_port)
{
    int iret = -1;
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(remote_port);
    inet_pton(AF_INET, remote_addr, &addr.sin_addr);
    if ((iret = connect(net_sock_fd(sockobj), (struct sockaddr*)&addr, sizeof(struct sockaddr_in))) != 0) {
        //DBG("connect() error: %s (ip: %s, port number: %d):\n", strerror(errno), remote_addr, remote_port);
        return -1;
    }

    return iret;
}

int net_connect_nonb(net_sockfd_t* sockobj, char* remote_addr, unsigned short remote_port, int timeout)
{
    int iret = -1;
    int length = 0;
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(remote_port);
    inet_pton(AF_INET, remote_addr, &addr.sin_addr);

    //net_set_socket_noblock(sockobj);
    if ((iret = connect(net_sock_fd(sockobj), (struct sockaddr*)&addr, sizeof(struct sockaddr_in))) != 0) {
        if(EINPROGRESS == errno) {
            fd_set wfds;
            fd_set rfds;
            FD_ZERO(&wfds);
            FD_SET(net_sock_fd(sockobj), &wfds);
            rfds = wfds;

            struct timeval tv;
            tv.tv_sec  = timeout;
            tv.tv_usec = 0;
            if((iret = select(net_sock_fd(sockobj) + 1, &rfds, &wfds, NULL, &tv)) == 0)
                return -1;

            if(FD_ISSET(net_sock_fd(sockobj), &rfds) || FD_ISSET(net_sock_fd(sockobj), &wfds)) {
                length = sizeof(int);
                if(getsockopt(net_sock_fd(sockobj), SOL_SOCKET, SO_ERROR, &iret, (socklen_t *)&length) < 0) {
                    return -1;
                }
                if (0 != iret)
                    return -1;
            } else {
                //DBG("select error\n");
                return -1;
            }

        } else {
            return -1;
        }

    }
    return iret;
}

int net_tcp_connect(net_sockfd_t* sockobj, char *ip, int port, int timeout)
{
    if (net_socket(sockobj, AF_INET, SOCK_STREAM) < 0)
        return -1;
    net_set_socket_noblock(sockobj);
    if (net_connect_nonb(sockobj, ip, port, timeout) != 0) {
        net_close(sockobj);
        return -1;
    }

    return 0;
}

int net_tcp_connect_block(net_sockfd_t* sockobj, char *ip, int port)
{
    if (net_socket(sockobj, AF_INET, SOCK_STREAM) < 0)
        return -1;

    if (net_connect(sockobj, ip, port) != 0) {
        net_close(sockobj);
        return -1;
    }

    return 0;
}

int net_send(net_sockfd_t* sockobj, const void *buf, int len)
{
    int length = 0, iret;
    while (length < len) {
        iret = send(net_sock_fd(sockobj), buf + length, len - length, 0);
        if (iret < 0) {
            if (EINTR == errno) {
                usleep(1000);
                continue;
            }

            //DBG("send : %s\n", strerror(errno));
            return iret;
        } else if (0 == iret) {
            break;
        }

        length += iret;
    }
    return length;
}

int net_sendn(net_sockfd_t* sockobj, const void *buf, int len)
{
    int length = 0, iret;
    while (length < len) {
        iret = send(net_sock_fd(sockobj), buf + length, len - length, 0);
        if (iret < 0) {
            if (EINTR == errno || errno == EAGAIN) {
                usleep(1000);
                continue;
            }

            //DBG("send : %s\n", strerror(errno));
            return iret;
        } else if (0 == iret) {
            break;
        }

        length += iret;
    }
    return length;
}

int net_send_timeout(net_sockfd_t* sockobj, const char* inData, const int inLength, struct timeval* tvTimeOut)
{
    int iRet = 0;
    int sendLen = 0;
    fd_set writeSet;

    while (sendLen < inLength) {
        FD_ZERO(&writeSet);
        FD_SET(net_sock_fd(sockobj), &writeSet);
        iRet = select(net_sock_fd(sockobj) + 1, NULL, &writeSet, NULL, tvTimeOut);
        if (iRet < 0) {
            if (errno == EINTR && errno == EAGAIN ) {
                usleep(1000);
                continue;
            }

            perror("select error");
            return -1;
        } else if (iRet == 0) {
            //DBG("Send() over time\n");
            return sendLen;
        }

        iRet = send(net_sock_fd(sockobj), inData + sendLen, inLength - sendLen, 0);
        if (iRet < 0) {
            perror("Send error");
            if (errno != EINTR && errno != EAGAIN ) {
                //DBG("Send() socket %d error \n", net_sock_fd(sockobj));
                return -1;
            } else {
                continue;
            }
        }
        sendLen += iRet;
    }

    return sendLen;
}

int net_sendto(net_sockfd_t* sockobj, const void *buf, int len,
               char *ip, unsigned short port)
{
    int iret;
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, ip, &addr.sin_addr);
    iret = net_sendto2(sockobj, buf, len, (struct sockaddr *)&addr, sizeof(struct sockaddr_in));

    return iret;
}

int net_sendto2(net_sockfd_t* sockobj, const void *buf, int buff_len,
                struct sockaddr * ptr_addr, int addr_len)
{
    int iret;

DATA_SEND:
    iret = sendto(net_sock_fd(sockobj), buf, buff_len, 0,
                  ptr_addr, addr_len);

    if (iret < 0) {
        if(EINTR == errno || errno == EAGAIN) {
            usleep(1000);
            goto DATA_SEND;
        }

        //DBG("sendto : %s, addr: %s\n", strerror(errno), inet_ntoa(((struct sockaddr_in*)(&sockobj->remote_addr))->sin_addr));
        return iret;
    }

    return iret;
}

int net_sendto_peer(net_sockfd_t* sockobj, const void *buf, int buff_len)
{
    int iret;

DATA_SEND:
    iret = sendto(net_sock_fd(sockobj), buf, buff_len, 0,
                  (struct sockaddr *)&sockobj->remote_addr, sizeof(struct sockaddr));

    if (iret < 0) {
        if(EINTR == errno || errno == EAGAIN) {
            usleep(1000);
            goto DATA_SEND;
        }

        //DBG("sendto : %s, socket: %d, addr: %s:%d\n", strerror(errno), sockobj->sockfd, inet_ntoa(((struct sockaddr_in*)(&sockobj->remote_addr))->sin_addr), htons(((struct sockaddr_in*)(&sockobj->remote_addr))->sin_port));
        return iret;
    }

    return iret;
}


int net_recv(net_sockfd_t* sockobj, void *buf, int len)
{
    int recv_len = 0;

RECV_DATA:
    recv_len = recv(net_sock_fd(sockobj), buf, len, 0);
    if (recv_len == -1 && (EINTR == errno || errno == EAGAIN)) {
        usleep(1000);
        goto RECV_DATA;
    }

    return recv_len;
}

int net_recvfrom(net_sockfd_t* sockobj, void *buf, int buff_len)
{
    int recv_len = 0;
    socklen_t len = sizeof(struct sockaddr_storage);
RECV_DATA:
    recv_len = recvfrom(net_sock_fd(sockobj), buf, buff_len, 0,
                        (struct sockaddr *)&sockobj->remote_addr, &len);
    if (recv_len == -1 && (EINTR == errno || errno == EAGAIN)) {
        usleep(1000);
        goto RECV_DATA;
    }

    return recv_len;
}

int net_close(net_sockfd_t* sockobj)
{
    if ( -1 != net_sock_fd(sockobj)) {
        close(net_sock_fd(sockobj));
        net_sock_fd(sockobj) = -1;
    }
    return 0;
}

int mcast_join (net_sockfd_t* sockobj, char *ip)
{
    struct ip_mreq mreq;
    int iret = inet_pton(AF_INET, ip, &mreq.imr_multiaddr.s_addr);
    if (1 != iret || !IN_IS_ADDR_MULTICAST(ntohl(mreq.imr_multiaddr.s_addr))) {
        DBG("address is not multicast address \n");
        return -1;
    }
    mreq.imr_interface.s_addr = INADDR_ANY;
    return setsockopt(net_sock_fd(sockobj), IPPROTO_IP, IP_ADD_MEMBERSHIP,
                      &mreq, sizeof(mreq));


    return 0;
}

int net_mcast_leave(net_sockfd_t* sockobj, char *ip)
{
    struct ip_mreq mreq;
    int iret = inet_pton(AF_INET, ip, &mreq.imr_multiaddr.s_addr);
    if (1 != iret || !IN_IS_ADDR_MULTICAST(ntohl(mreq.imr_multiaddr.s_addr))) {
        DBG("address is not multicast address \n");
        return -1;
    }
    mreq.imr_interface.s_addr = INADDR_ANY;
    return setsockopt(net_sock_fd(sockobj), IPPROTO_IP, IP_DROP_MEMBERSHIP,
                      &mreq, sizeof(mreq));

    return 0;
}

int net_set_multicast_loop(net_sockfd_t* sockobj)
{
    int opt = 1;
    return setsockopt(net_sock_fd(sockobj), IPPROTO_IP, IP_MULTICAST_LOOP,
                      &opt, sizeof(opt));
}

int net_bcast_join (net_sockfd_t* sockobj)
{
    const int opt = 1;
    return setsockopt(net_sock_fd(sockobj), SOL_SOCKET, SO_BROADCAST, &opt, sizeof(opt));

}

int net_set_socket_noblock(net_sockfd_t* sockobj)
{
    int flags = fcntl(net_sock_fd(sockobj), F_GETFL, 0);
    return (fcntl(net_sock_fd(sockobj), F_SETFL, flags|O_NONBLOCK) >= 0);
}

int net_set_socket_block(net_sockfd_t* sockobj)
{
    int flags = fcntl(net_sock_fd(sockobj), F_GETFL, 0);
    return (fcntl(net_sock_fd(sockobj), F_SETFL, flags&(~O_NONBLOCK)) >= 0);
}

int net_set_reuse_addr(net_sockfd_t* sockobj, int flag)
{
    if (setsockopt(net_sock_fd(sockobj), SOL_SOCKET, SO_REUSEADDR,
                   &flag, sizeof(flag)) < 0) {
        DBG("setsockopt(SO_REUSEADDR) error \n");
        return -1;
    }
    return 0;
}

int net_set_sendbuf_size(net_sockfd_t* sockobj, int isize)
{
    socklen_t size_len = sizeof(isize);
    if (setsockopt(net_sock_fd(sockobj), SOL_SOCKET, SO_SNDBUF,
                   (char*)&isize, size_len) < 0) {
        DBG("SetSocketSendBufSize error \n");
        return -1;
    }
    return 0;
}

int net_get_sendbuf_size(net_sockfd_t* sockobj)
{
    int cur_size;
    socklen_t size_len = sizeof(cur_size);
    if (getsockopt(net_sock_fd(sockobj), SOL_SOCKET, SO_SNDBUF,
                   (char*)&cur_size, &size_len) < 0) {
        DBG("GetSendBufferSize() error ");
        return -1;
    }
    return cur_size;
}

int net_set_recvbuf_size(net_sockfd_t* sockobj, int isize)
{
    socklen_t size_len = sizeof(isize);
    if (setsockopt(net_sock_fd(sockobj), SOL_SOCKET, SO_RCVBUF,
                   (char*)&isize, size_len) < 0) {
        DBG("SetSocketRcvBufSize error \n");
        return -1;
    }
    return 0;
}

int net_get_recvbuf_size(net_sockfd_t* sockobj)
{
    int cur_size;
    socklen_t size_len = sizeof(cur_size);
    if (getsockopt(net_sock_fd(sockobj), SOL_SOCKET, SO_RCVBUF,
                   (char*)&cur_size, &size_len) < 0) {
        DBG("GetRecvBufferSize() error ");
        return -1;
    }

    return cur_size;
}

int net_read_timeout(net_sockfd_t* sockobj, int timeout)
{
    struct timeval tv;
    fd_set rdfd;
    int ret = 0;

wait_again:
    FD_ZERO(&rdfd);
    tv.tv_sec  = timeout / 1000;
    tv.tv_usec = timeout % 1000 * 1000;
    FD_SET(net_sock_fd(sockobj), &rdfd);
    ret = select(net_sock_fd(sockobj) + 1, &rdfd, NULL, NULL, &tv);
    if (ret < 0 && (EINTR == errno || errno == EAGAIN))
        goto wait_again;    /* interrupted by signal, try again */
    return ret;
}

int net_write_timeout(net_sockfd_t* sockobj, int timeout)
{
    struct timeval tv;
    fd_set wrfd;
    int ret = 0;

wait_again:
    FD_ZERO(&wrfd);
    tv.tv_sec  = timeout / 1000;
    tv.tv_usec = timeout % 1000 * 1000;
    FD_SET(net_sock_fd(sockobj), &wrfd);
    ret = select(net_sock_fd(sockobj) + 1, NULL, &wrfd, NULL, &tv);
    if (ret < 0 && (EINTR == errno || errno == EAGAIN))
        goto wait_again;    /* interrupted by signal, try again */
    return ret;
}


int net_readn_timeout(net_sockfd_t* sockobj, void *buf, int len, unsigned int timeout)
{
    if (net_read_timeout(sockobj, timeout) <= 0) {
        return -1;
    }

    int lenth = net_recv(sockobj, buf, len);
    if (lenth <= 0) {
        return -1;
    }

    return lenth;
}

int net_tcp_server(net_sockfd_t* sockobj, char *ip, unsigned short port, int blockflag)
{
    if (net_socket(sockobj, AF_INET, SOCK_STREAM) < 0)
        return -1;

    net_set_reuse_addr(sockobj, 1);
    if (blockflag)
        net_set_socket_noblock(sockobj);

    if (net_bind(sockobj, ip, port) < 0) {
        net_close(sockobj);
        return -1;
    }

    if (net_listen(sockobj, 64) < 0) {
        net_close(sockobj);
        return -1;
    }

    return 0;
}

int net_udp_server(net_sockfd_t* sockobj, char *ip, unsigned short port)
{
    memset(sockobj, 0, sizeof(net_sockfd_t));
    if (net_socket(sockobj, AF_INET, SOCK_DGRAM) < 0)
        return -1;

    net_set_reuse_addr(sockobj, 1);
    net_set_socket_noblock(sockobj);

    if (net_bind(sockobj, ip, port) < 0) {
        net_close(sockobj);
        return -1;
    }

    return 0;
}

int net_udp_client(net_sockfd_t* sockobj)
{
    if (net_socket(sockobj, AF_INET, SOCK_DGRAM) < 0)
        return -1;
    return 0;
}

int net_wait_writeable(int sockfd, int milliseconds)
{
    struct pollfd fds;

wait_again:
    memset(&fds, 0, sizeof(struct pollfd));

    fds.fd     = sockfd;
    fds.events = POLLOUT;

    int ret = poll(&fds, 1, milliseconds);
    if (ret < 0 && (EINTR == errno || errno == EAGAIN))
        goto wait_again;    /* interrupted by signal, try again */

    return ret;
}

int net_wait_readable(int sockfd, int milliseconds)
{
    struct pollfd fds;

wait_again:
    memset(&fds, 0, sizeof(struct pollfd));

    fds.fd     = sockfd;
    fds.events = POLLIN;

    int ret = poll(&fds, 1, milliseconds);
    if (ret < 0 && (EINTR == errno || errno == EAGAIN))
        goto wait_again;    /* interrupted by signal, try again */

    return ret;
}

int net_read_timedwait(int fd, void *buf, size_t count, int milliseconds)
{
    int n = 0;

    int ret = net_wait_readable(fd, milliseconds);
    if (ret <= 0) {
        DBG("net read fail\n");
        return ret;
    }

read_again:
    n = read(fd, buf, count);
    if (n < 0) {
        if (n < 0 && (errno == EINTR || errno == EAGAIN))
            goto read_again;   /* Call read() again. */
        return -1;
    }

    return n;
}

static int net_write_timedwait(int fd, const void *buf, size_t count, int milliseconds)
{
    int n;

    int ret = net_wait_writeable(fd, milliseconds);
    if (ret <= 0) {
        DBG("net write fail\n");
        return ret;
    }

write_again:
    n = write(fd, buf, count);
    if (n < 0) {
        if (n < 0 && (errno == EINTR || errno == EAGAIN))
            goto write_again;   /* Call write() again. */
        return -1;
    }

    return n;
}

int net_writen_timedwait(int fd, void *buf, size_t count)
{
    ssize_t n;
    size_t left = count;
    const char *ptr = buf;

    while (left > 0) {
        n = net_write_timedwait(fd, ptr, left, 10 * 1000);
        if (n <= 0)
            return -1;

        left -= n;
        ptr += n;
    }

    return count;
}
