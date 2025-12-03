import { useState, useEffect, useRef, useCallback } from 'react';

interface UseWebSocketReturn {
  lastMessage: MessageEvent | null;
  sendMessage: (message: string) => void;
  reconnect: () => void;
  disconnect: () => void;
}

export const useWebSocket = (url: string | null): UseWebSocketReturn => {
  const [lastMessage, setLastMessage] = useState<MessageEvent | null>(null);
  const websocketRef = useRef<WebSocket | null>(null);
  const urlRef = useRef(url);

  useEffect(() => {
    urlRef.current = url;
  }, [url]);

  const connect = useCallback(() => {
    if (!urlRef.current) return;
    
    websocketRef.current = new WebSocket(urlRef.current);
    
    websocketRef.current.onmessage = (event) => {
      setLastMessage(event);
    };
    
    websocketRef.current.onclose = () => {
      console.log('WebSocket connection closed');
    };
    
    websocketRef.current.onerror = (error) => {
      console.error('WebSocket error:', error);
    };
  }, []);

  const disconnect = useCallback(() => {
    if (websocketRef.current && websocketRef.current.readyState === WebSocket.OPEN) {
      websocketRef.current.close();
      websocketRef.current = null;
    }
  }, []);

  // Connect when URL is provided
  useEffect(() => {
    if (url) {
      connect();
    } else {
      disconnect();
    }
    
    return () => {
      disconnect();
    };
  }, [url, connect, disconnect]);

  const sendMessage = useCallback((message: string) => {
    if (websocketRef.current?.readyState === WebSocket.OPEN) {
      websocketRef.current.send(message);
    }
  }, []);

  const reconnect = useCallback(() => {
    disconnect();
    connect();
  }, [connect, disconnect]);

  return { lastMessage, sendMessage, reconnect, disconnect };
};