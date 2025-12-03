import React from 'react';
import Header from './Header';
import ControlPanel from './ControlPanel';
import WaterTankAlert from './WaterTankAlert';
import { useRobot } from '../context/RobotContext';

const Layout: React.FC = () => {
  const { showWaterAlert } = useRobot();

  return (
    <div className="min-h-screen bg-gray-50 flex flex-col" dir="rtl">
      <Header />
      <main className="flex-grow flex flex-col items-center justify-center p-4">
        {showWaterAlert && <WaterTankAlert />}
        <ControlPanel />
      </main>
    </div>
  );
};

export default Layout;