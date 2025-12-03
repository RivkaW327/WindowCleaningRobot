import React, { createContext, useContext, useState, useEffect, ReactNode } from 'react';
import { useWebSocket } from '../hooks/useWebSocket';
import { turnOnRobot, turnOffRobot } from '../services/apiService';

interface RobotContextType {
  isRobotOn: boolean;
  isLoading: boolean;
  error: string | null;
  showWaterAlert: boolean;
  turnOn: () => Promise<void>;
  turnOff: () => Promise<void>;
  confirmWaterRefill: () => void;
}

const RobotContext = createContext<RobotContextType | undefined>(undefined);

export const useRobot = () => {
  const context = useContext(RobotContext);
  if (context === undefined) {
    throw new Error('useRobot must be used within a RobotProvider');
  }
  return context;
};

interface RobotProviderProps {
  children: ReactNode;
}

export const RobotProvider: React.FC<RobotProviderProps> = ({ children }) => {
  const [isRobotOn, setIsRobotOn] = useState<boolean>(false);
  const [isLoading, setIsLoading] = useState<boolean>(false);
  const [error, setError] = useState<string | null>(null);
  const [showWaterAlert, setShowWaterAlert] = useState<boolean>(false);

  // Initialize WebSocket connection
  const { lastMessage, sendMessage, reconnect, disconnect } = useWebSocket(
    isRobotOn ? `ws://10.0.0.6:81` : null
  );

  useEffect(() => {
    if (lastMessage?.data === 'fill_water_tank') {
      setShowWaterAlert(true);
    }
  }, [lastMessage]); 

  const turnOn = async () => {
    try {
      setIsLoading(true);
      setError(null);
      await turnOnRobot();
      setIsRobotOn(true);
      reconnect();
    } catch (err) {
      setError('החיבור לרובוט נכשל');
    } finally {
      setIsLoading(false);
    }
  };

  const turnOff = async () => {
    try {
      setIsLoading(true);
      setError(null);
      await turnOffRobot();
      setIsRobotOn(false);
      disconnect();
    } catch (err) {
      setError('החיבור לרובוט נכשל');
    } finally {
      setIsLoading(false);
    }
  };

  const confirmWaterRefill = () => {
    setShowWaterAlert(false);
    if (isRobotOn) {
      sendMessage('refilled');
    }
  };

  const value = {
    isRobotOn,
    isLoading,
    error,
    showWaterAlert,
    turnOn,
    turnOff,
    confirmWaterRefill,
  };

  return <RobotContext.Provider value={value}>{children}</RobotContext.Provider>;
};